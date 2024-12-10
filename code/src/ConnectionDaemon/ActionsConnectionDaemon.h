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
#include "../Timer.h"

#define TIMER_PERIOD_MS 50

class ActionsConnectionDaemon : public DispatcherClient {
protected:
	Timer *m_conCheckTimer;
	Timer *m_waitTimeoutTimer;
	int m_ConectionDaemonCoid;
public:
	ActionsConnectionDaemon(int coidForTimerEvents);
	virtual ~ActionsConnectionDaemon();

	virtual void sendConnectionLost();
	virtual void sendConnectionEst();
	virtual void sendExtCheckCon();

	virtual void setConCheckTimer();
	virtual void setConCheckWaitTimeoutTimer();
	virtual void stopConCheckWaitTimeoutTimer();

};

#endif /* CONNECTIONDAEMON_ACTIONSCONNECTIONDAEMON_H_ */
