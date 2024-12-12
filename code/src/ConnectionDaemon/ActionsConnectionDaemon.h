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

<<<<<<< HEAD
#define TIMER_PERIOD_MS 5000
=======
#define TIMER_PERIOD_CON_CHECK_MS 2500
#define TIMER_PERIOD_TIMEOUT_MS 3000
>>>>>>> a6452b5b58e83b08c9d392afba8d6844dbfe4b5b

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

	virtual void setConCheckTimer();
	virtual void setConCheckWaitTimeoutTimer();
	virtual void stopConCheckWaitTimeoutTimer();

	DispatcherClient *m_connectionDaemonHandler;

};

#endif /* CONNECTIONDAEMON_ACTIONSCONNECTIONDAEMON_H_ */
