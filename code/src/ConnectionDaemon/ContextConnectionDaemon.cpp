/*
 * ContextConnectionDaemon.cpp
 *
 *  Created on: 06.12.2024
 *      Author: ftnk1
 */

#include "ContextConnectionDaemon.h"
#include "ConnectionDaemonPseudoStartState.h"
#include "ContextConnectionDaemonData.h"
#include "../Timer.h"
#include  "../Events.h"

ContextConnectionDaemon::ContextConnectionDaemon(Actions *shared_action) : action(shared_action) {
	state = new ConnectionDaemonPseudoStartState();
	state->setData(&data);
	state->setAction(shared_action);

	Timer conCheckTimer = new Timer();
	Timer waitTimeoutTimer = new Timer();
	state->setConCheckTimer(conCheckTimer);
	state->setWaitTimeoutTimer(waitTimeoutTimer);

	state->enterViaPseudoStart();
}

ContextConnectionDaemon::~ContextConnectionDaemon() {
	delete state;
}

//forward all events

void ContextConnectionDaemon::timerEventConCheck(uint32_t val){
	state->timerEventConCheck(val);
};
void ContextConnectionDaemon::timerEventConCheckWaitTimeout(uint32_t val){
	state->timerEventConCheckWaitTimeout(val);
};
void ContextConnectionDaemon::intEstop(uint32_t val){
	state->intEstop(val);
};
void ContextConnectionDaemon::extCheckCon(uint32_t val){
	state->extCheckCon(val);
};


