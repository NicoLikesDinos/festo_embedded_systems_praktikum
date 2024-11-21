#include "SensorKontext.h"
#include <iostream>

SensorKontext::SensorKontext(int SensorKontextID, const char* SensorKontextName)
: m_sensorKontextID(SensorKontextID), m_sensorKontextName(SensorKontextName)
{
    m_kontextCHID = name_attach(NULL, SensorKontextName , 0);
    if (m_kontextCHID == NULL) {
        perror("m_dispatchChannel");
        exit(EXIT_FAILURE);
    }

	m_subscriptionThread = std::thread(&SensorKontext::subscriptionRoutine, this);
    m_dispatchThread = std::thread(&SensorKontext::forwardRoutine, this);

    std::cout << "[Dispatcher] Gestartet..." << std::endl;
}

SensorKontext::~SensorKontext() {
    // thread wird KILL_THREAD gesendet
    int coid = name_open(m_sensorKontextName, 0);
    if (coid != -1) {
        MsgSendPulse(coid, -1, KILL_THREAD, 0);
    }

    // auf beide threads warten
    m_subscriptionThread.join();

    // beide channel schließen
    name_detach(m_kontextCHID, 0);

    kill();

    std::cout << "[Dispatcher] Destructor" << std::endl;
}


void SensorKontext::registerPiece(int coid) {
    m_pieces.push_back(coid);
}

void SensorKontext::unregisterPiece(int coid) {
    m_pieces.remove(coid);
}

void SensorKontext::forwardEvent(int event_type, int value) {
    if(m_pieces.empty()) {
    	// if im error zustand
    		// return
    	// if im normalen modus
    		// fehler and dispatcher schicken
    }
    MsgSendPulse(m_pieces.front(), -1, event_type, value);
}

void SensorKontext::subscriptionRoutine() {
    while (true) {
        _pulse msg;
        if (MsgReceivePulse(m_kontextCHID->chid, &msg, sizeof(_pulse), nullptr) < 0 || IS_SYSTEM_MESSAGE(msg.code)) {
            if (_PULSE_CODE_DISCONNECT == msg.code) {
                ConnectDetach(msg.scoid);
            }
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

void SensorKontext::forwardRoutine(){
	subscribe(m_sensorKontextID);
    while (true) {
        Client::Event event = listen();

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
