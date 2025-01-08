/*
 * WaitingForConnectionEstMachine.cpp
 *
 *  Created on: 04.12.2024
 *      Author: pfks9
 */

#include "WaitingForConnectionEstMachine.h"
#include "SubEstopMachine.h"

void WaitingForConnectionEstMachine::entry(){
	action->lampsShowConnectionLost();
	LOG("[MachineFSM]: entered ConnectionLost")
}

void WaitingForConnectionEstMachine::connectionEst(uint32_t val){
	leavingState();
	new(this)SubEstopMachine;
	enterByConEstEntryPoint();
}

