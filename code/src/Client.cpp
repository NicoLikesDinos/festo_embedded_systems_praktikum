/*
 * Client.cpp
 *
 *  Created on: 08.11.2024
 *      Author: Nico, Paul
 */

#include <iostream>
#include <string>
#include <cstring>
#include <sys/neutrino.h>
#include <sys/dispatch.h>
#include "Client.h"
#include "Dispatcher.h"

Client::Client() {
    m_chanid = ChannelCreate(0);
    if (m_chanid == -1) {
        perror("channel create");
        exit(EXIT_FAILURE);
    }
    
    m_coid = ConnectAttach(0, 0, m_chanid, _NTO_SIDE_CHANNEL, 0);
    if (m_coid == -1) {
        perror("ConnectAttach");
        exit(EXIT_FAILURE);
    }
}

Client::~Client() {
    ConnectDetach(m_coid);
    ConnectDetach(m_chanid);
}

void Client::listen() {
    _pulse msg;

    if (MsgReceivePulse(m_chanid, &msg, sizeof(_pulse), nullptr) < 0) {
        perror("MsgReceive");
        exit(EXIT_FAILURE);
    }

    std::cout << "[Client] Empfangenes Event: " << (int)msg.code << " Wert: " << msg.value.sival_int << std::endl;
}

void Client::sendMessageToDispatcher(int code, int value) {
    int dispatcher_coid = name_open(DISPATCHER_NAME, 0);
    if (dispatcher_coid < 0) {
        perror("name_open");
        exit(EXIT_FAILURE);
    }

    if (MsgSendPulse(dispatcher_coid, -1, code, value) < 0) {
        perror("MsgSend");
        exit(EXIT_FAILURE);
    }

    name_close(dispatcher_coid);
}

void Client::subscribe(int event_type) {
    sendMessageToDispatcher(event_type | REGISTER_MASK, m_coid);
}

void Client::unsubscribe(int event_type) {
    sendMessageToDispatcher(event_type | REGISTER_MASK, DISPATCHER_UNREGISTER_MESSAGE);
}
