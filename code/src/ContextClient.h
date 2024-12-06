/*
 * ContextClient.h
 *
 *  Created on: 05.12.2024
 *      Author: Nico
 */

#ifndef SRC_CONTEXTCLIENT_H_
#define SRC_CONTEXTCLIENT_H_

#include "DispatcherClient.h"

#include <iostream>
#include <sys/neutrino.h>
#include <sys/dispatch.h>
#include <list>
#include "Events.h"

// This class is only extending the DispatcherClient by implementing subscription to sensor context classes

class ContextClient : public DispatcherClient {
public:
	ContextClient();
	virtual ~ContextClient();

protected:
    void subscribeContext(const char* sensorContextGNSName);
    void unsubscribeContext(const char* sensorContextGNSName);
    void unsubscribeAllContexts();

    std::list<const char*> m_subscribedContexts;

private:
    void sendSubscriptionMessage(const char* contextGNSName, int code, int clientCoId);
};

#endif /* SRC_CONTEXTCLIENT_H_ */
