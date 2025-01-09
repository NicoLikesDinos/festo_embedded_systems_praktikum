#include "SensorContext.h"
#include "../util.h"

#include <iostream>
#include "../global.h"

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

    std::cout << "[SensorContext " << m_sensorContextGNSName << "] Started..." << std::endl;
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

    std::cout << "[SensorContext " << m_sensorContextGNSName << "] Destructor" << std::endl;
}

void SensorContext::registerPiece(int coid) {
    m_pieces.push_back(coid);
}

void SensorContext::unregisterPiece(int coid) {
    m_pieces.remove(coid);
}

void SensorContext::forwardEvent(Event event) {
    if(m_pieces.empty()) {
    	// ignore unexpected events if the value is 0
    	if (event.value) {
    		ErrorPayload errorPayload;
			errorPayload.position = m_sensorPosition;
			sendEvent(ERROR_UNEXPECTED_EVENT, *(int*)&errorPayload);
			LOG("[SensorContext " << m_sensorContextGNSName << "] unexpected event at " << m_sensorContextGNSName)
    	}
    }
    else
    {
    	MsgSendPulse(m_pieces.front(), -1, event.type, event.value);
    	LOG("[SensorContext " << m_sensorContextGNSName << "] forwarding event type: " << event.type << "  value: " << event.value)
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
            LOG("[SensorContext " << m_sensorContextGNSName << "] subscriptionRoutine: got subscription")
        }
        else if (msg.code == UNSUBSCRIBE) {
            unregisterPiece(msg.value.sival_int);
            LOG("[SensorContext " << m_sensorContextGNSName << "] subscriptionRoutine: got UN-subscription")
        }
    }
}

void SensorContext::forwardingEventRoutine() {
	for (auto& eventType : m_sensorEventIDs) {
		//std::cout << "[SensorContext] forwardingEventRoutine subscribing to event.type: " << eventType << std::endl;
		subscribe(eventType);
		LOG("[SensorContext " << m_sensorContextGNSName << "]::forwardingEventRoutine subscribe on" << eventType)
	}

	for (int i = ERROR_EVENT_START + 1; i < ERROR_EVENT_END; i++) {
		subscribe(i);
	}

	subscribe(E_STOP);
	subscribe(CONNECTION_LOST);
	subscribe(E_STOP_CLR);
	subscribe(EXT_ESTOP);
	subscribe(RUNNING);
	subscribe(PAUSE);

    while (true) {
        Event event = listen();

        //std::cout << "[SensorContext] forwardingEventRoutine got event.type: " << event.type << std::endl;

        if (event.type == KILL_THREAD) {
        	return;
        }

        if ((ERROR_EVENT_START < event.type && event.type < ERROR_EVENT_END)
        		|| event.type == E_STOP || event.type == EXT_ESTOP || event.type == CONNECTION_LOST || event.type == RUNNING || event.type == PAUSE) {
        	if (event.type == ERROR_CLR || event.type == RUNNING) {
        		if(m_errorState){
        			LOG("[SensorContext " << m_sensorContextGNSName << "] errorState set to: false ")
					m_errorState = false;
					//LOG("[SensorContext] errorState = false")
					onErrorClr();
        		}
        		// eigentlich war es so gedacht dass eine sensorContext klasse mehrere event typen verarbeiten kann. hier ist das momentan nicht möglich

        		//TODO: forwardEvent on errorCLR an subscriptions bzw. error wenn value ==1 und keine subscribed
        		//sendEvent(m_sensorEventIDs[0], m_sensorBlocked);

        	}
        	else {
        		LOG("[SensorContext " << m_sensorContextGNSName << "] errorState set to: true ")
        		m_errorState = true;
        		//LOG("[SensorContext] errorState = true because event: "<< event.type)
        	}
        }
        if(event.type == m_sensorEventIDs[0]) {
        	if(m_sensorEventIDs[0] == HS_SAMPLE){
        		if(isInToleranceAbs(event.value, (int)g_calibrationValues.beltHeight, 300, 300)){
        			m_sensorBlocked = false;
        			//LOG("[SensorContext] HS_SAMPLE sensorFree")
        		}else{
        			m_sensorBlocked = true;
        			//LOG("[SensorContext] HS_SAMPLE sensorBlocked")
        		}

        	}else{
        		m_sensorBlocked = event.value;
        	}

    		//LOG("[SensorContext] m_errorState" << m_errorState)
			onEvent(event);
        	if (!m_errorState) {
				forwardEvent(event);
        	}
        }
        //LOG("[SensorContext] got event: "<< event.type << " val: " << event.value)
    }
}

bool SensorContext::checkIfClear() {
	LOG("[SensorContext " << m_sensorContextGNSName << "]::checkIfClear return sensorBlocked: "<< m_sensorBlocked << " Id: " << m_sensorEventIDs[0])
	return !m_sensorBlocked;
}


void SensorContext::onErrorClr() {
	Event onErrorClrEvent;
	onErrorClrEvent.type = m_sensorEventIDs[0];

	if((m_sensorEventIDs[0] == HS_SAMPLE) && (!m_pieces.empty())){
		if(!m_sensorBlocked){
			onErrorClrEvent.value = g_calibrationValues.beltHeight;
		}else{
			//HS_SAMPLE no need to repeat on errorCLR if not belt
			return;
		}
	}else{
		onErrorClrEvent.value = static_cast<int>(m_sensorBlocked);
	}
	forwardEvent(onErrorClrEvent);



	// can be overwritten
}

void SensorContext::onEvent(Event event) {
	// can be overwritten
}
