/*
 * ConnectionDaemonHandler.h
 *
 *  Created on: 10.12.2024
 *      Author: ftnk1
 */

#ifndef SRC_CONNECTIONDAEMON_CONNECTIONDAEMONHANDLER_H_
#define SRC_CONNECTIONDAEMON_CONNECTIONDAEMONHANDLER_H_

#include "../DispatcherClient.h"
#include "ContextConnectionDaemon.h"
#include "ActionsConnectionDaemon.h"
#include "../Events.h"
#include <iostream>
#include <thread>
#include <map>

class ConnectionDaemonHandler : public DispatcherClient {
private:
	typedef void (ContextConnectionDaemon::* fmptr) (uint32_t val);

	std::thread m_ConDaemonThread;

	std::map<int,fmptr> m_eventsMap = {
			{TIMER_EVENT_CONCHECK,  &ContextConnectionDaemon::forwardTimerEventConCheck},
			{TIMER_EVENT_CONCHECK_WAIT_TIMEOUT,  &ContextConnectionDaemon::forwardTimerEventConCheckWaitTimeout},
			{E_STOP, &ContextConnectionDaemon::forwardIntEstop},
			{EXT_CHECK_CON,  &ContextConnectionDaemon::forwardExtCheckCon}
	};
	void connectionDaemonRoutine();
public:
	ConnectionDaemonHandler();
	virtual ~ConnectionDaemonHandler();
};

#endif /* SRC_CONNECTIONDAEMON_CONNECTIONDAEMONHANDLER_H_ */
