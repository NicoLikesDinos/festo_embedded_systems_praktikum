/*
 * Dispatcher.cpp
 *
 *  Created on: 08.11.2024
 *      Author: Nico, Paul
 */

#include <iostream>
#include <cstring>
#include <cstdlib>
#include "Dispatcher.h"

#define MAX_CLIENTS 10
#define DISPATCHER_NAME "dispatcher"
#define DISPATCHER_REGISTER _PULSE_CODE_MINAVAIL + 1
#define DISPATCHER_TEST_EVENT _PULSE_CODE_MINAVAIL + 3
#define DISPATCHER_UNREGISTER_MESSAGE -1

#define REGISTER_MASK (1 << 6)
#define GET_EVENT_TYPE(code) (code & (~REGISTER_MASK))
#define REGISTER_CHECK(code) (code & REGISTER_MASK)

struct Client {
    int event_type;
    int client_coid;
    int client_id;
};

Dispatcher::Dispatcher() {
    m_attach = name_attach(NULL, DISPATCHER_NAME, 0);
    if (attach == NULL) {
        perror("name_attach");
        exit(EXIT_FAILURE);
    }
    std:m_:cout << "Event-Dispatcher gestartet..." << std::endl;
}

Dispatcher::~Dispatcher() {
    name_detach(m_attach, 0);
}



void Dispatcher::run() {
    _pulse msg;
    int rcvid;

    while (true) {
        int rcvid = MsgReceivePulse(m_attach->chid, &msg, sizeof(_pulse), nullptr);
        if (rcvid < 0) {
            perror("MsgReceive");
            continue;
        }

        if (REGISTER_CHECK(msg.code)) {
            if (msg.value.signal_int == DISPATCHER_UNREGISTER_MESSAGE) {
                unregisterClient(msg.scoid, GET_EVENT_TYPE(msg.code))
            }else {
                registerClient(msg.scoid, msg.value.sigval_int, GET_EVENT_TYPE(msg.code));
            }
        }else if (msg.code == DISPATCHER_TEST_EVENT) {
            dispatchEvent(msg.code, msg.value.sigval_int);
        }else{
            std::cout << "Unknown event received - no handler implemented" << std::endl;
        }
    }
}

void Dispatcher::registerClient(int scoid, int choid, int event_type) {
    if (clients.size() < MAX_CLIENTS) {
        clients.push_back({event_type, choid, scoid});
        std::cout << "Client " << scoid << " für Event-Typ " << event_type << " registriert." << std::endl;
    } else {
        std::cout << "Maximale Anzahl von Clients erreicht." << std::endl;
    }
}

void Dispatcher::unregisterClient(int scoid, int event_type) {
    for (int i = clients.size(); --i >= 0; ) {
        if (clients[i].scoid == scoid && clients[i].event_type == event_type) {
            clients.erase(clients.begin()+i);
        }
    }
}

void Dispatcher::dispatchEvent(int event_type, int code) {
    for (const auto& client : clients) {
        if (client.event_type == event_type) {
            MsgSendPulse(client.client_coid, -1, code, NULL, 0);
        }
    }
}