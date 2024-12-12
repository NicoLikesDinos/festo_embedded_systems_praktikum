/*
 * Client.cpp
 *
 *  Created on: 08.11.2024
 *      Author: Nico, Paul
 */

#include "DispatcherClient.h"

#include <iostream>
#include <string>
#include <cstring>
#include <sys/neutrino.h>
#include <sys/dispatch.h>
#include "Dispatcher.h"
#include "Events.h"
#include "util.h"

DispatcherClient::DispatcherClient() {
    m_chanid = ChannelCreate(0);
    if (m_chanid == -1) {
        perror("[DispatcherClient] channel create");
        exit(EXIT_FAILURE);
    }
    
    m_coid = ConnectAttach(0, 0, m_chanid, _NTO_SIDE_CHANNEL, 0);
    if (m_coid == -1) {
        perror("[DispatcherClient] ConnectAttach");
        exit(EXIT_FAILURE);
    }
}

DispatcherClient::~DispatcherClient() {
	LOG("[DispatcherClient] destructior")
	unsubscribeAll();
    ConnectDetach(m_coid);
    ConnectDetach(m_chanid);
}

DispatcherClient::Event DispatcherClient::listen() {
    _pulse msg;

    if (MsgReceivePulse(m_chanid, &msg, sizeof(_pulse), nullptr) < 0) {
        perror("[DispatcherClient] MsgReceive");
        exit(EXIT_FAILURE);
    }

    //std::cout << "[DispatcherClient] Empfangenes Event " << (int)msg.code << " Wert " << msg.value.sival_int << std::endl;

    return { msg.code, msg.value.sival_int };
}

void DispatcherClient::sendEvent(Event event) {
	sendEvent(event.type, event.value);
}

void DispatcherClient::sendEvent(int code, int value) {
	int dispatcherCoid = -1;

    if (EXTERNAL_EVENT_START < code && code < EXTERNAL_EVENT_END) {
    	dispatcherCoid = name_open(DISPATCHER_EXTERNAL_EVENTS_NAME, 0);
    }
    else {
    	dispatcherCoid = name_open(DISPATCHER_NAME, 0);
    }

    if (dispatcherCoid < 0) {
        perror("[DispatcherClient] name_open");
        exit(EXIT_FAILURE);
    }

    if (MsgSendPulse(dispatcherCoid, -1, code, value) < 0) {
        perror("[DispatcherClient] MsgSend");
        exit(EXIT_FAILURE);
    }

    name_close(dispatcherCoid);
}

void DispatcherClient::sendSubscriptionMessage(bool subscribe, int code, int value) {
	int dispatcherSubscriptionCoid = name_open(subscribe ? DISPATCHER_SUBSCRIBE : DISPATCHER_UNSUBSCRIBE, 0);
	if (dispatcherSubscriptionCoid < 0) {
		perror("[DispatcherClient] name_open");
		exit(EXIT_FAILURE);
	}

	if (MsgSendPulse(dispatcherSubscriptionCoid, -1, code, value) < 0) {
		perror("[DispatcherClient] MsgSend");
		exit(EXIT_FAILURE);
	}

	name_close(dispatcherSubscriptionCoid);
}

void DispatcherClient::subscribe(int eventType) {
	m_subscribedEvents.push_back(eventType);
	sendSubscriptionMessage(true, eventType, m_coid);
}

void DispatcherClient::unsubscribe(int eventType) {
	m_subscribedEvents.remove(eventType);
	sendSubscriptionMessage(false, eventType, m_coid);
}

void DispatcherClient::unsubscribeAll() {
    while(!m_subscribedEvents.empty()) {
    	unsubscribe(*m_subscribedEvents.begin());
    }
}

void DispatcherClient::kill() {
    if (MsgSendPulse(m_coid, -1, KILL_THREAD, 0) < 0) {
        perror("[DispatcherClient] MsgSend");
        exit(EXIT_FAILURE);
    }
}
