#include "SensorKontext.h"

SensorKontext::SensorKontext(int SensorKontextID, const char* SensorKontextName) {
    m_kontextCHID = name_attach(NULL, SensorKontextName , 0);
    if (m_kontextCHID == NULL) {
        perror("m_dispatchChannel");
        exit(EXIT_FAILURE);
    }

	m_subscriptionThread = std::thread(&SensorKontext::subscriptiomRoutine, this);
    m_dispatchThread = std::thread(&SensorKontext::dispatchRoutine, this);

    std::cout << "[Dispatcher] Gestartet..." << std::endl;
}

SensorKontext::~SensorKontext() {
    // thread wird KILL_THREAD gesendet
    int coid = name_open(DISPATCHER_NAME, 0);
    if (coid != -1)
    {
        MsgSendPulse(coid, -1, KILL_THREAD, 0);
    }

    // auf beide threads warten
    m_subscriptionThread.join();

    // beide channel schließen
    name_detach(m_kontextCHID, 0);

    std::cout << "[Dispatcher] Destructor" << std::endl;
}


void SensorKontext::registerPiece(int coid) {
    m_pieces.push_back(coid);
}

void SensorKontext::unregisterPiece(int coid) {
    m_pieces.remove(coid);
}

void SensorKontext::dispatchEvent(int event_type, int value) {
    if(m_pieces.empty()) {
        return;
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

    void SensorKontext::dispatchRoutine(){
        while (true) {
            Client::Event event = listen();
            dispatchEvent(event.type, event.value);
        }
    }
}
