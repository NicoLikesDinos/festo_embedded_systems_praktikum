/*
 * ResetMachine.cpp
 *
 *  Created on: 14.01.2025
 *      Author: pfks9
 */

#include "ResetMachine.h"
#include "WaitingForConnectionEstMachine.h"
#include "SubEstopMachine.h"
#include "IdleMachine.h"
#include "../../context/LightContext.h"

void ResetMachine::entry(){
	action->send(RESET_MACHINE);
	action->send(SET_LIGHT, LIGHT_WAITING_EXTERNAL_RESET);
	LOG("[MachineFSM]: entered ResetMachine")
	action->setRepeatingTimer();
}

void ResetMachine::exit(){
	action->send(EXT_RESET);
}

void ResetMachine::extReset(uint32_t val){
	action->stopRepeatingTimer();
	leavingState();
	new(this) IdleMachine;
	enterByDefaultEntryPoint();
}

void ResetMachine::timerEvent(uint32_t val){
	action->send(EXT_RESET);
}

void ResetMachine::connectionLost(uint32_t val){
	leavingState();
	new(this)WaitingForConnectionEstMachine;
	enterByDefaultEntryPoint();
}
void ResetMachine::extEstop(uint32_t val){
	if(val == 1){
		leavingState();
		new(this)SubEstopMachine;
		enterByExternalEstopEntryPoint();
	}else{
		perror("Error in SubOperationErrorMachine got extEstop(val) != 1");
	}
}
void ResetMachine::intEstop(uint32_t val){
	if(val == 1){
		leavingState();
		new(this)SubEstopMachine;
		enterByDefaultEntryPoint();
	}else{
		perror("Error in SubOperationErrorMachine got intEstop(val) != 1");
	}
}
