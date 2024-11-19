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
#include "Events.h"

#define MAX_CLIENTS 10
#define DISPATCHER_TEST_EVENT _PULSE_CODE_MINAVAIL + 3
#define DISPATCHER_UNREGISTER_MESSAGE -1

#define GET_EVENT_TYPE(code) (code & (~SUBSCRIBE_MASK))
#define SUBSCRIBE_CHECK(code) (code & SUBSCRIBE_MASK)
#define IS_SYSTEM_MESSAGE(code) (code < _PULSE_CODE_MINAVAIL || code > _PULSE_CODE_MAXAVAIL)

Dispatcher::Dispatcher() {
    m_dispatchChannel = name_attach(NULL, DISPATCHER_NAME, 0);
    if (m_dispatchChannel == NULL) {
        perror("m_dispatchChannel");
        exit(EXIT_FAILURE);
    }

    m_subscribeChannel = name_attach(NULL, DISPATCHER_SUBSCRIBE, 0);
    if (m_subscribeChannel == NULL) {
        perror("m_subscribeChannel");
        exit(EXIT_FAILURE);
    }

	m_dispatchThread = std::thread(&Dispatcher::dispatchRoutine, this);
	m_subscriptionThread = std::thread(&Dispatcher::subscriptionRoutine, this);

    std::cout << "[Dispatcher] Gestartet..." << std::endl;
}

Dispatcher::~Dispatcher() {
	// beiden threads wird KILL_THREAD gesendet
	int coid = name_open(DISPATCHER_NAME, 0);
	if (coid != -1)
	{
		MsgSendPulse(coid, -1, KILL_THREAD, 0);
	}

	coid = name_open(DISPATCHER_SUBSCRIBE, 0);
	if (coid != -1)
	{
		MsgSendPulse(coid, -1, KILL_THREAD, 0);
	}

	// auf beide threads warten
    m_dispatchThread.join();
    m_subscriptionThread.join();

    // beide channel schließen
    name_detach(m_dispatchChannel, 0);
    name_detach(m_subscribeChannel, 0);

    std::cout << "[Dispatcher] Destructor" << std::endl;
}

void Dispatcher::dispatchRoutine() {
    while (true) {
        _pulse msg;
        if (MsgReceivePulse(m_dispatchChannel->chid, &msg, sizeof(_pulse), nullptr) < 0 || IS_SYSTEM_MESSAGE(msg.code)) {
        	if (_PULSE_CODE_DISCONNECT == msg.code) {
        		ConnectDetach(msg.scoid);
        	}
            continue;
        }

        if (msg.code == KILL_THREAD) {
        	return;
        }
        //else if (msg.code == DISPATCHER_TEST_EVENT) {
            dispatchEvent(msg.code, msg.value.sival_int);
        //}
        //else {
        //    std::cout << "[Dispatcher] Unknown event received - no handler implemented" << std::endl;
        //}
    }
}

void Dispatcher::subscriptionRoutine() {
	 while (true) {
		_pulse msg;
		if (MsgReceivePulse(m_subscribeChannel->chid, &msg, sizeof(_pulse), nullptr) < 0 || IS_SYSTEM_MESSAGE(msg.code)) {
			if (_PULSE_CODE_DISCONNECT == msg.code) {
				ConnectDetach(msg.scoid);
			}
			continue;
		}

        if (msg.code == KILL_THREAD) {
        	return;
        }
		else if (SUBSCRIBE_CHECK(msg.code)) {
			registerClient(msg.value.sival_int, msg.value.sival_int, GET_EVENT_TYPE(msg.code));
		}
		else {
			unregisterClient(msg.value.sival_int, GET_EVENT_TYPE(msg.code));
		}
	 }
}

void Dispatcher::registerClient(int scoid, int choid, int event_type) {
    if (m_clients.size() < MAX_CLIENTS) {
        m_clients.push_back({event_type, choid, scoid});
        //std::cout << "[Dispatcher] Client " << scoid << " für Event Typ " << event_type << " registriert." << std::endl;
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
