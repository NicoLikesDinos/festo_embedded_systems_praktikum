/*
 * ContextClient.cpp
 *
 *  Created on: 05.12.2024
 *      Author: Nico
 */

#include "ContextClient.h"

ContextClient::ContextClient() : DispatcherClient() {
	// nothing to do this is only extending the dispatcher client by implementing subscription to context classes
}

ContextClient::~ContextClient() {
	unsubscribeAllContexts();
}

void ContextClient::sendSubscriptionMessage(const char* contextGNSName, int code, int clientCoId) {
	int contextSubscriptionCoid = name_open(contextGNSName, 0);
	if (contextSubscriptionCoid < 0) {
		perror("[ContextClient] name_open");
		exit(EXIT_FAILURE);
	}

	if (MsgSendPulse(contextSubscriptionCoid, -1, code, clientCoId) < 0) {
		perror("[ContextClient] MsgSend");
		exit(EXIT_FAILURE);
	}

	name_close(contextSubscriptionCoid);
}

void ContextClient::subscribeContext(const char* contextName) {
	m_subscribedContexts.push_back(contextName);
	sendSubscriptionMessage(contextName, SUBSCRIBE, m_coid);
}

void ContextClient::unsubscribeContext(const char* contextName) {
	m_subscribedContexts.remove(contextName);
	sendSubscriptionMessage(contextName, UNSUBSCRIBE, m_coid);
}

void ContextClient::unsubscribeAllContexts() {
	std::list<const char*>::reverse_iterator it;
    for (it = m_subscribedContexts.rbegin(); it != m_subscribedContexts.rend(); it++) {
    	unsubscribeContext(*it);
    }
}
