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
	ContextConnectionDaemon(ActionsConnectionDaemon *shared_action);
	virtual ~ContextConnectionDaemon();

	virtual void forwardTimerEventConCheck(uint32_t val);
	virtual void forwardTimerEventConCheckWaitTimeout(uint32_t val);
	virtual void forwardIntEstop(uint32_t val);
	virtual void forwardExtCheckCon(uint32_t val);
};

#endif /* CONNECTIONDAEMON_CONTEXTCONNECTIONDAEMON_H_ */
