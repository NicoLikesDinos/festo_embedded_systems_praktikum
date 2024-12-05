#include "SensorContext.h"
#include "util.h"

#include <iostream>

SensorContext::SensorContext(std::vector<int> SensorKontextID, const char* sensorContextGNSName)
: m_sensorEventIDs(SensorKontextID), m_sensorContextGNSName(sensorContextGNSName)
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

void SensorContext::forwardEvent(int eventType, int value) {
    if(m_pieces.empty()) {
    	// if im error zustand
    		// return
    	// if im normalen modus
    		// fehler and dispatcher schicken
    	return;
    }
    MsgSendPulse(m_pieces.front(), -1, eventType, value);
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
        DispatcherClient::Event event = listen();

        //std::cout << "[SensorContext] forwardingEventRoutine got event.type: " << event.type << std::endl;

        if (event.type == KILL_THREAD) {
        	return;
        }

        // if event.type == error
        	// fehler modus
        // if event.type == error_clear
        	// normaler modus

        // if value == true
        	// sensorblocked = true
        // if value == false
        	// sensorblocked = false

        forwardEvent(event.type, event.value);
    }
}
