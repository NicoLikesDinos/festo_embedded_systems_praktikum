/*
 * PauseMachine.cpp
 *
 *  Created on: 04.12.2024
 *      Author: pfks9
 */

#include "PauseMachine.h"
#include "WaitingForConnectionEstMachine.h"
#include "SubEstopMachine.h"
#include "RunningMachine.h"
#include "ResetMachine.h"
#include "../../context/LightContext.h"

void PauseMachine::entry(){
	action->send(PAUSE);
	action->send(SET_LIGHT, LIGHT_STOP);
	LOG("[MachineFSM]: entered Pause")
}

void PauseMachine::resetLong(uint32_t val){
	leavingState();
	action->send(RESET_MACHINE);
	new(this) ResetMachine;
	enterByDefaultEntryPoint();
}

void PauseMachine::startShort(uint32_t val){
	leavingState();
	new(this) RunningMachine;
	enterByDefaultEntryPoint();
}

void PauseMachine::connectionLost(uint32_t val){
	leavingState();
	new(this)WaitingForConnectionEstMachine;
	enterByDefaultEntryPoint();
}
void PauseMachine::extEstop(uint32_t val){
	if(val == 1){
		leavingState();
		new(this)SubEstopMachine;
		enterByExternalEstopEntryPoint();
	}else{
		perror("Error in SubOperationErrorMachine got extEstop(val) != 1");
	}
}
void PauseMachine::intEstop(uint32_t val){
	if(val == 1){
		leavingState();
		new(this)SubEstopMachine;
		enterByDefaultEntryPoint();
	}else{
		perror("Error in SubOperationErrorMachine got intEstop(val) != 1");
	}
}
