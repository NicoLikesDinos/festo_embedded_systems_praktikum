/*
 * ContextConnectionDaemon.cpp
 *
 *  Created on: 06.12.2024
 *      Author: ftnk1
 */

#include "ContextConnectionDaemon.h"
#include "ConnectionDaemonPseudoStartState.h"
#include "ContextConnectionDaemonData.h"

ContextConnectionDaemon::ContextConnectionDaemon(ActionsConnectionDaemon *shared_action) {
	action = shared_action;
	state = new ConnectionDaemonPseudoStartState();
	state->setData(&data);
	state->setAction(shared_action);

	state->enterByDefaultEntryPoint();
}

ContextConnectionDaemon::~ContextConnectionDaemon() {
	delete state;
}

//forward all events

void ContextConnectionDaemon::forwardTimerEventConCheck(uint32_t val){
	state->timerEventConCheck(val);
};
void ContextConnectionDaemon::forwardTimerEventConCheckWaitTimeout(uint32_t val){
	state->timerEventConCheckWaitTimeout(val);
};
void ContextConnectionDaemon::forwardIntEstop(uint32_t val){
	state->intEstop(val);
};
void ContextConnectionDaemon::forwardExtCheckCon(uint32_t val){
	state->extCheckCon(val);
};


