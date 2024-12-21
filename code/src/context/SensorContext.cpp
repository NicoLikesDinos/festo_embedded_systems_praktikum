#include "SensorContext.h"
#include "../util.h"

#include <iostream>

SensorContext::SensorContext(std::vector<int> sensorEventIDs, const char* sensorContextGNSName, ErrorPayload::Positions sensorPosition)
: m_sensorEventIDs(sensorEventIDs), m_sensorContextGNSName(sensorContextGNSName), m_sensorPosition(sensorPosition), m_sensorBlocked(false), m_errorState(false)
{
    m_contextCHID = name_attach(NULL, m_sensorContextGNSName , 0);
    if (m_contextCHID == NULL) {
        perror("m_dispatchChannel");
        exit(EXIT_FAILURE);
    }

	m_subscriptionThread = std::thread(&SensorContext::subscriptionRoutine, this);
    m_dispatchThread = std::thread(&SensorContext::forwardingEventRoutine, this);

    std::cout << "[SensorContext] Started..." << std::endl;
}

SensorContext::~SensorContext() {
    // thread wird KILL_THREAD gesendet
    int coid = name_open(m_sensorContextGNSName, 0);
    if (coid != -1) {
        MsgSendPulse(coid, -1, KILL_THREAD, 0);
    }

    m_subscriptionThread.join();
    name_detach(m_contextCHID, 0);

    kill();
    m_dispatchThread.join();

    std::cout << "[SensorContext] Destructor" << std::endl;
}

void SensorContext::registerPiece(int coid) {
    m_pieces.push_back(coid);
}

void SensorContext::unregisterPiece(int coid) {
    m_pieces.remove(coid);
}

void SensorContext::forwardEvent(Event event) {
    if(m_pieces.empty()) {
    	if (!m_errorState) {
    		ErrorPayload errorPayload;
			errorPayload.position = m_sensorPosition;
			sendEvent(ERROR_UNEXPECTED_EVENT, *(int*)&errorPayload);
    	}
    }
    else
    {
    	MsgSendPulse(m_pieces.front(), -1, event.type, event.value);
    }
}

void SensorContext::subscriptionRoutine() {
    while (true) {
    	_pulse msg;
        if (!receiveAppPulse(m_contextCHID->chid, &msg, sizeof(_pulse), nullptr)) {
        	continue;
        }

        if (msg.code == KILL_THREAD) {
            return;
        }
        else if (msg.code == SUBSCRIBE) {
            registerPiece(msg.value.sival_int);
        }
        else if (msg.code == UNSUBSCRIBE) {
            unregisterPiece(msg.value.sival_int);
        }
    }
}

void SensorContext::forwardingEventRoutine() {

	for (auto& eventType : m_sensorEventIDs) {
		//std::cout << "[SensorContext] forwardingEventRoutine subscribing to event.type: " << eventType << std::endl;
		subscribe(eventType);
	}

    while (true) {
        Event event = listen();

        //std::cout << "[SensorContext] forwardingEventRoutine got event.type: " << event.type << std::endl;

        if (event.type == KILL_THREAD) {
        	return;
        }

        if (ERROR_EVENT_START < event.type && event.type < ERROR_EVENT_END) {
        	if (m_errorState && event.type == ERROR_CLR) {
        		// eigentlich war es so gedacht dass eine sensorContext klasse mehrere event typen verarbeiten kann. hier ist das momentan nicht möglich
        		sendEvent(m_sensorEventIDs[0], m_sensorBlocked);
        		m_errorState = false;
        	}
        	else {
        		m_errorState = true;
        	}
        }
        else {
        	m_sensorBlocked = event.value;
            forwardEvent(event);
        }
    }
}

bool SensorContext::checkIfClear() {
	return !m_sensorBlocked;
}

void SensorContext::onErrorClr(){
	//TODO: etwas sinnvolles?? oder auch leer lassen
}

void SensorContext::onEvent(Event& event){
	//TODO: etwas sinnvolles?? oder auch leer lassen
}
