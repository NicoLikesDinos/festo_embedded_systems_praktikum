/*
 * ActionsConnectionDaemon.h
 *
 *  Created on: 06.12.2024
 *      Author: ftnk1
 */

#ifndef CONNECTIONDAEMON_ACTIONSCONNECTIONDAEMON_H_
#define CONNECTIONDAEMON_ACTIONSCONNECTIONDAEMON_H_

#include "../Events.h"
#include "../Timer.h"
#include "../DispatcherClient.h"


#define TIMER_PERIOD_CON_CHECK_MS 750
#define TIMER_PERIOD_TIMEOUT_MS 1000


class ActionsConnectionDaemon {
protected:
	Timer *m_conCheckTimer;
	Timer *m_waitTimeoutTimer;
	int m_connectionDaemonCoid;
public:
	ActionsConnectionDaemon(DispatcherClient *connectionDaemonHandler);
	virtual ~ActionsConnectionDaemon();

	virtual void sendConnectionLost();
	virtual void sendConnectionEst();
	virtual void sendExtCheckCon();

	virtual void setConCheckWaitTimeoutTimer();
	virtual void stopConCheckWaitTimeoutTimer();
	virtual void setRepeatingConCheckTimer();

	DispatcherClient *m_connectionDaemonHandler;

};

#endif /* CONNECTIONDAEMON_ACTIONSCONNECTIONDAEMON_H_ */
