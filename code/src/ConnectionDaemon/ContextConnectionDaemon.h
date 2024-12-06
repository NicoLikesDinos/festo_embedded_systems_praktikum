/*
 * ContextConnectionDaemon.h
 *
 *  Created on: 06.12.2024
 *      Author: ftnk1
 */

#ifndef CONNECTIONDAEMON_CONTEXTCONNECTIONDAEMON_H_
#define CONNECTIONDAEMON_CONTEXTCONNECTIONDAEMON_H

#include "BaseStateConnectionDaemon.h"
#include "ActionsConnectionDaemon.h"

class ContextConnectionDaemon {
private:
	BaseStateConnectionDaemon *state;
	ActionsConnectionDaemon *action;
	ContextConnectionDaemonData data;
public:
	ContextConnectionDaemon(Actions *shared_action);
	virtual ~ContextConnectionDaemon();

	void timerEventConCheck(uint32_t val){};
	void timerEventConCheckWaitTimeout(uint32_t val){};
	void intEstop(uint32_t val){};
	void extCheckCon(uint32_t val){};
};

#endif /* CONNECTIONDAEMON_CONTEXTCONNECTIONDAEMON_H_ */
