/*
 * ActionsConnectionDaemon.h
 *
 *  Created on: 06.12.2024
 *      Author: ftnk1
 */

#ifndef CONNECTIONDAEMON_ACTIONSCONNECTIONDAEMON_H_
#define CONNECTIONDAEMON_ACTIONSCONNECTIONDAEMON_H_

#include "../Events.h"
#include "../DispatcherClient.h"

class ActionsConnectionDaemon : public DispatcherClient {
public:
	virtual ~ActionsConnectionDaemon();
	virtual void setConCheckWaitTimeoutTimer();
	virtual void stopConCheckWaitTimeoutTimer();
	virtual void setConCheckTimer();
	virtual void sendConnectionLost();
	virtual void sendConnectionEst();
	virtual void sendExtCheckCon();

};

#endif /* CONNECTIONDAEMON_ACTIONSCONNECTIONDAEMON_H_ */
