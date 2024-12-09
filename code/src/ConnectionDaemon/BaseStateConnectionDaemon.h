/*
 * BaseStateConnectionDaemon.h
 *
 *  Created on: 06.12.2024
 *      Author: ftnk1
 */

#ifndef CONNECTIONDAEMON_BASESTATECONNECTIONDAEMON_H_
#define CONNECTIONDAEMON_BASESTATECONNECTIONDAEMON_H_

#include "ActionsConnectionDaemon.h"
#include "ContextConnectionDaemonData.h"
#include "../Timer.h"

class BaseStateConnectionDaemon {
protected:
	ContextConnectionDaemonData *data;
	ActionsConnectionDaemon *action;
	Timer *conCheckTimer;
	Timer *waitTimeoutTimer;

public:
	BaseStateConnectionDaemon();
	virtual ~BaseStateConnectionDaemon();

	void setData(ContextMachineData *data);
	void setAction(ActionsMachine *action);
	void BaseStateConnectionDaemon::setConCheckTimer(ActionsConnectionDaemon *timer);
	void BaseStateConnectionDaemon::setWaitTimeoutTimer(ActionsConnectionDaemon *timer)

	virtual bool isPseudoStartState() {return false;};

	virtual void enterByDefaultEntryPoint(){entry();};
	virtual void enterByDefaultEntryPoint(uint32_t val){entry();};
	virtual void leavingState(){exit();};

	virtual void enterViaPseudoStart();
	// no enterViaDeepHistory possible here
	// no end state so no handleDefaultExit


	// entry/exit-actions
	virtual void entry(){};
	virtual void exit(){};


	//Trigger
	virtual void timerEventConCheck(uint32_t val){};
	virtual void timerEventConCheckWaitTimeout(uint32_t val){};
	virtual void intEstop(uint32_t val){};
	virtual void extCheckCon(uint32_t val){};
};



#endif /* CONNECTIONDAEMON_BASESTATECONNECTIONDAEMON_H_ */
