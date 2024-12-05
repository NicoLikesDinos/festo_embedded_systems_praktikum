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
#include "util.h"

#define MAX_CLIENTS 10
#define DISPATCHER_TEST_EVENT _PULSE_CODE_MINAVAIL + 3
#define DISPATCHER_UNREGISTER_MESSAGE -1

#define GET_EVENT_TYPE(code) (code & (~SUBSCRIBE_MASK))
#define SUBSCRIBE_CHECK(code) (code & SUBSCRIBE_MASK)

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

    std::cout << "[Dispatcher] Started..." << std::endl;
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

    std::cout << "[Dispatcher] Destroyed" << std::endl;
}

void Dispatcher::dispatchRoutine() {
    while (true) {
        //std::cout << "[Dispatcher] starting brv" << std::endl;
    	_pulse msg;
        if (!receiveAppPulse(m_dispatchChannel->chid, &msg, sizeof(_pulse), nullptr)) {
            //std::cout << "[Dispatcher] got sys message" << std::endl;
        	continue;
        }
        //std::cout << "[Dispatcher] got app message" << std::endl;

        if (msg.code == KILL_THREAD) {
            std::cout << "[Dispatcher] dispatchRoutine thread killed" << std::endl;
        	return;
        }
        //else if (msg.code == DISPATCHER_TEST_EVENT) {
		//std::cout << "[Dispatcher] dispatching event type: " << GET_EVENT_TYPE(msg.code) << std::endl;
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
        if (!receiveAppPulse(m_subscribeChannel->chid, &msg, sizeof(_pulse), nullptr)) {
        	continue;
        }

        if (msg.code == KILL_THREAD) {
        	return;
        }
		else if (SUBSCRIBE_CHECK(msg.code)) {
			//std::cout << "[Dispatcher] got subscription to type: " << GET_EVENT_TYPE(msg.code) << std::endl;
			registerClient(msg.value.sival_int, msg.value.sival_int, GET_EVENT_TYPE(msg.code));
		}
		else {
			unregisterClient(msg.value.sival_int, GET_EVENT_TYPE(msg.code));
		}
	 }
}

void Dispatcher::registerClient(int scoid, int choid, int eventType) {
    if (m_clients.size() < MAX_CLIENTS) {
        m_clients.push_back({eventType, choid, scoid});
        //std::cout << "[Dispatcher] Client " << scoid << " für Event Typ " << event_type << " registriert." << std::endl;
    } else {
        std::cout << "[Dispatcher] Maximum client count reached." << std::endl;
    }
}

void Dispatcher::unregisterClient(int coid, int eventType) {
	// liste wird rückwärts geloopt damit elemente ohne probleme entfernt werden können
    for (int i = m_clients.size(); --i >= 0; ) {
        if (m_clients[i].client_id == coid && m_clients[i].event_type == eventType) {
            m_clients.erase(m_clients.begin()+i);
        }
    }
}

void Dispatcher::dispatchEvent(int eventType, int value) {
    for (const auto& client : m_clients) {
        if (client.event_type == eventType) {
            MsgSendPulse(client.client_coid, -1, eventType, value);
        }
    }
}
