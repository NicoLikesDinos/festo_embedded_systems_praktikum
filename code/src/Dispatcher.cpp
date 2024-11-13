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
#define DISPATCHER_TEST_EVENT _PULSE_CODE_MINAVAIL + 3
#define DISPATCHER_UNREGISTER_MESSAGE -1

#define REGISTER_MASK (1 << 6)
#define GET_EVENT_TYPE(code) (code & (~REGISTER_MASK))
#define REGISTER_CHECK(code) (code & REGISTER_MASK)
#define UNREGISER_CHECK(value) (value & ~INT_MAX)
#define GET_CHANNEL_ID(value) (value & INT_MAX)
#define IS_SYSTEM_MESSAGE(code) (code < _PULSE_CODE_MINAVAIL || code > _PULSE_CODE_MAXAVAIL)

Dispatcher::Dispatcher() {
    m_attach = name_attach(NULL, DISPATCHER_NAME, 0);
    if (m_attach == NULL) {
        perror("name_attach");
        exit(EXIT_FAILURE);
    }
    std::cout << "[Dispatcher] Gestartet..." << std::endl;
}

Dispatcher::~Dispatcher() {
    name_detach(m_attach, 0);
}



void Dispatcher::run() {
    while (true) {
        _pulse msg;
        if (MsgReceivePulse(m_attach->chid, &msg, sizeof(_pulse), nullptr) < 0 || IS_SYSTEM_MESSAGE(msg.code)) {
        	if (_PULSE_CODE_DISCONNECT == msg.code) {
        		ConnectDetach(msg.scoid);
        	}
            continue;
        }

        if (REGISTER_CHECK(msg.code)) {
            if (UNREGISER_CHECK(msg.value.sival_int)) {
                unregisterClient(GET_CHANNEL_ID(msg.value.sival_int), GET_EVENT_TYPE(msg.code));
            }else {
                registerClient(GET_CHANNEL_ID(msg.value.sival_int), msg.value.sival_int, GET_EVENT_TYPE(msg.code));
            }
        }else if (msg.code == DISPATCHER_TEST_EVENT) {
            dispatchEvent(msg.code, msg.value.sival_int);
        }else{
            std::cout << "[Dispatcher] Unknown event received - no handler implemented" << std::endl;
        }
    }
}

void Dispatcher::registerClient(int scoid, int choid, int event_type) {
    if (m_clients.size() < MAX_CLIENTS) {
        m_clients.push_back({event_type, choid, scoid});
        std::cout << "[Dispatcher] Client " << scoid << " für Event Typ " << event_type << " registriert." << std::endl;
    } else {
        std::cout << "[Dispatcher] Maximale Anzahl von Clients erreicht." << std::endl;
    }
}

void Dispatcher::unregisterClient(int scoid, int event_type) {
	// liste wird rückwärts geloopt damit elemente ohne probleme entfernt werden können
    for (int i = m_clients.size(); --i >= 0; ) {
        if (m_clients[i].client_id == scoid && m_clients[i].event_type == event_type) {
            m_clients.erase(m_clients.begin()+i);
        }
    }
}

void Dispatcher::dispatchEvent(int event_type, int value) {
    for (const auto& client : m_clients) {
        if (client.event_type == event_type) {
            MsgSendPulse(client.client_coid, -1, event_type, value);
        }
    }
}
