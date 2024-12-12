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

#include "global.h"

#define DISPATCHER_NAME_EXT_FESTO_1 "dispatcher_1"
#define DISPATCHER_NAME_EXT_FESTO_2 "dispatcher_2"

#define DISPATCHER_NAME_EXT_OWN (g_isFesto1 ? DISPATCHER_NAME_EXT_FESTO_1 : DISPATCHER_NAME_EXT_FESTO_2)
#define DISPATCHER_NAME_EXT_OTHER (g_isFesto1 ? DISPATCHER_NAME_EXT_FESTO_2 : DISPATCHER_NAME_EXT_FESTO_1)

#define MAX_CLIENTS 50
#define DISPATCHER_TEST_EVENT _PULSE_CODE_MINAVAIL + 3
#define DISPATCHER_UNREGISTER_MESSAGE -1

Dispatcher::Dispatcher() {
    std::cout << "[Dispatcher] Starting..." << std::endl;

    m_dispatchChannel = name_attach(NULL, DISPATCHER_NAME, 0);
    if (m_dispatchChannel == NULL) {
        perror("m_dispatchChannel");
        exit(EXIT_FAILURE);
    }

    m_extDispatchChannelIn = name_attach(NULL, DISPATCHER_NAME_EXT_OWN, NAME_FLAG_ATTACH_GLOBAL);
    if (m_extDispatchChannelIn == NULL) {
    	printf("[Dispatcher] Warning! External dispatcher not found!\n");
        //perror("m_extDispatchChannel");
        //exit(EXIT_FAILURE);
    }
	std::cout << "[Dispatcher] " << DISPATCHER_NAME_EXT_OWN << " created" << std::endl;

    m_subscribeChannel = name_attach(NULL, DISPATCHER_SUBSCRIBE, 0);
    if (m_subscribeChannel == NULL) {
        perror("m_subscribeChannel");
        exit(EXIT_FAILURE);
    }

    m_unsubscribeChannel = name_attach(NULL, DISPATCHER_UNSUBSCRIBE, 0);
    if (m_subscribeChannel == NULL) {
        perror("m_subscribeChannel");
        exit(EXIT_FAILURE);
    }

	m_dispatchThread = std::thread(&Dispatcher::dispatchRoutine, this);
	m_extDispatchThread = std::thread(&Dispatcher::extDispatchRoutine, this);
	m_subscriptionThread = std::thread(&Dispatcher::subscriptionRoutine, this);
	m_unsubscriptionThread = std::thread(&Dispatcher::unsubscriptionRoutine, this);
}

Dispatcher::~Dispatcher() {
	LOG("[Dispatcher] destructor")
	// allen threads wird KILL_THREAD gesendet
	int coid = name_open(DISPATCHER_NAME, 0);
	if (coid != -1)
	{
		MsgSendPulse(coid, -1, KILL_THREAD, 0);
	}

	coid = name_open(DISPATCHER_NAME_EXT_OWN, NAME_FLAG_ATTACH_GLOBAL);
	if (coid != -1)
	{
		MsgSendPulse(coid, -1, KILL_THREAD, 0);
	}

	coid = name_open(DISPATCHER_SUBSCRIBE, 0);
	if (coid != -1)
	{
		MsgSendPulse(coid, -1, KILL_THREAD, 0);
	}

	coid = name_open(DISPATCHER_UNSUBSCRIBE, 0);
	if (coid != -1)
	{
		MsgSendPulse(coid, -1, KILL_THREAD, 0);
	}

	// auf beide threads warten
    m_dispatchThread.join();
    m_extDispatchThread.join();
    m_subscriptionThread.join();
    m_unsubscriptionThread.join();

    // alle channel schließen
    name_detach(m_dispatchChannel, 0);
    name_detach(m_extDispatchChannelIn, 0);
    name_detach(m_subscribeChannel, 0);
    name_detach(m_unsubscribeChannel, 0);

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

        if (msg.code == E_STOP) {
        	LOG("[Dispatcher] E_STOP")
        }

        else if (msg.code == CONNECTION_EST) {
        	LOG("[Dispatcher] CONNECTION_EST")
        }

        else if (msg.code == CONNECTION_LOST) {
        	LOG("[Dispatcher] CONNECTION_LOST")
        }
        else {
        	LOG("[Dispatcher] got event " << (int)msg.code)
        }

        if (EXTERNAL_EVENT_START < msg.code && msg.code < EXTERNAL_EVENT_END) {
        	std::cout << "[Dispatcher] gonna send " << (int)msg.code << std::endl;
        	dispatchExtEvent(msg.code, msg.value.sival_int);
        	continue;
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

void Dispatcher::extDispatchRoutine() {
    while (true) {
    	_pulse msg;
        if (!receiveAppPulse(m_extDispatchChannelIn->chid, &msg, sizeof(_pulse), nullptr)) {
        	continue;
        }

        if (msg.code == KILL_THREAD) {
            std::cout << "[Dispatcher] extDispatchRoutine thread killed" << std::endl;
        	return;
        }

        LOG("[Dispatcher] external even " << (int)msg.code << " received")

        dispatchEvent(msg.code, msg.value.sival_int);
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

        std::cout << "[Dispatcher] sub " << (int)msg.code << std::endl;

        registerClient(msg.value.sival_int, msg.value.sival_int, msg.code);
	 }
}

void Dispatcher::unsubscriptionRoutine() {
	 while (true) {
    	_pulse msg;
        if (!receiveAppPulse(m_unsubscribeChannel->chid, &msg, sizeof(_pulse), nullptr)) {
        	continue;
        }

        if (msg.code == KILL_THREAD) {
        	return;
        }

        std::cout << "[Dispatcher] unsub " << (int)msg.code << std::endl;

		unregisterClient(msg.value.sival_int, msg.code);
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
	for (int i = m_clients.size(); --i >= 0; ) {
        if (m_clients[i].event_type == eventType) {
        	// unsubscribe if send failed
            if (MsgSendPulse(m_clients[i].client_coid, -1, eventType, value) != 0) {
            	m_clients.erase(m_clients.begin()+i);
            }
        }
    }
}

void Dispatcher::dispatchExtEvent(int eventType, int value) {
	//std::cout << "[Dispatcher] Sending external message to " << DISPATCHER_NAME_EXT_OTHER << std::endl;
	int externalCoId = name_open(DISPATCHER_NAME_EXT_OTHER, NAME_FLAG_ATTACH_GLOBAL);
	if (externalCoId == -1) {
		std::cout << "[Dispatcher] Warning! " << DISPATCHER_NAME_EXT_OTHER << " could not be reached" << std::endl;
		name_close(externalCoId);
		name_detach(m_extDispatchChannelIn, 0);
	    m_extDispatchChannelIn = name_attach(NULL, DISPATCHER_NAME_EXT_OWN, NAME_FLAG_ATTACH_GLOBAL);
	    if (m_extDispatchChannelIn == NULL) {
	    	printf("[Dispatcher] Warning! External dispatcher not found!\n");
	        //perror("m_extDispatchChannel");
	        //exit(EXIT_FAILURE);
	    }
		return;
	}

	//std::cout << "[Dispatcher] Message send to " << DISPATCHER_NAME_EXT_OTHER << std::endl;

	MsgSendPulse(externalCoId, -1, eventType, value);
	name_close(externalCoId);
}
