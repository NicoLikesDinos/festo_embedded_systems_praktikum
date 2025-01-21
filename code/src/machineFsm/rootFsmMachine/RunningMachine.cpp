/*
 * RunningMachine.cpp
 *
 *  Created on: 04.12.2024
 *      Author: pfks9
 */

#include "RunningMachine.h"
#include "WaitingForConnectionEstMachine.h"
#include "SubEstopMachine.h"
#include "SubOperationErrorMachine.h"
#include "PauseMachine.h"
#include "../../context/LightContext.h"

void RunningMachine::entry(){
	action->send(RUNNING);
	action->send(SET_LIGHT, LIGHT_RUNNING);
	LOG("[MachineFSM]: entered RUNning")
}

void RunningMachine::stopShort(uint32_t val) {
	leavingState();
	new(this) PauseMachine;
	enterByDefaultEntryPoint();
}

void RunningMachine::errorItemLost(uint32_t val) {
	leavingState();
	new(this) SubOperationErrorMachine;
	LOG("[RunningMachine] got errorItemLost  id: " << ((ErrorPayload)val).itemID << " pos: " << ((ErrorPayload)val).position)
	OUTPUT("ERROR Item Lost - Item-ID:" << ((ErrorPayload)val).itemID)
	enterByDefaultEntryPoint(val);
}

void RunningMachine::errorUnexpectedEvent(uint32_t val){
	leavingState();
	new(this) SubOperationErrorMachine;
	LOG("[RunningMachine] got errorUnexpectedEvent at: " << ((ErrorPayload)val).position)
	OUTPUT("ERROR Unexpected Event")
	enterByDefaultEntryPoint(val);
}

void RunningMachine::errorSwitchedItem(uint32_t val){
	leavingState();
	new(this) SubOperationErrorMachine;
	LOG("[RunningMachine] got errorSwitchedItem")
	OUTPUT("ERROR switched Item")
	enterByDefaultEntryPoint(val);
}

void RunningMachine::errorSorting(uint32_t val){
	leavingState();
	new(this) SubOperationErrorMachine;
	LOG("[RunningMachine] got errorSorting")
	OUTPUT("ERROR sorting")
	enterByDefaultEntryPoint(val);
}

void RunningMachine::errorStuckItem(uint32_t val){
	leavingState();
	new(this) SubOperationErrorMachine;
	LOG("[RunningMachine] got errorStuckItem")
	OUTPUT("ERROR stuck item")
	enterByDefaultEntryPoint(val);
}

void RunningMachine::errorTooHigh(uint32_t val){
	leavingState();
	new(this) SubOperationErrorMachine;
	LOG("[RunningMachine] got errorTooHigh")
	OUTPUT("ERROR item too high for machine")
	enterByDefaultEntryPoint(val);
}

void RunningMachine::connectionLost(uint32_t val){
	leavingState();
	new(this)WaitingForConnectionEstMachine;
	enterByDefaultEntryPoint();
}

void RunningMachine::extEstop(uint32_t val){
	if(val == 1){
		leavingState();
		new(this)SubEstopMachine;
		enterByExternalEstopEntryPoint();
	}else{
		perror("Error in SubOperationErrorMachine got extEstop(val) != 1");
	}
}

void RunningMachine::intEstop(uint32_t val){
	if(val == 1){
		leavingState();
		new(this)SubEstopMachine;
		enterByDefaultEntryPoint();
	}else{
		perror("Error in SubOperationErrorMachine got intEstop(val) != 1");
	}
}
