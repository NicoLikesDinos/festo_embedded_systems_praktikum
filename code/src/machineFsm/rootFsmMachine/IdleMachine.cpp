/*
 * IdleMachine.cpp
 *
 *  Created on: 04.12.2024
 *      Author: pfks9
 */

#include "IdleMachine.h"

void IdleMachine::entry(){
	action->send(Event::PAUSE);
}

void IdleMachine::startLong(uint32_t val){
	leavingState();
	new(this) SubCalibrationMachine;
	enterByDefaultEntryPoint();
}

void IdleMachine::startShort(uint32_t val){
	leavingState();

	if(action->checkCalibrationData()){
		new(this) RunningMachine;
	}else{
		new(this) CalibrationErrorMachine;
	}
	enterByDefaultEntryPoint();
}

void IdleMachine::connectionLost(uint32_t val){
	leavingState();
	new(this)WaitingForConnectionEstMachine;
	enterByDefaultEntryPoint();
}
void IdleMachine::extEstop(uint32_t val){
	if(val == 1){
		leavingState();
		new(this)SubEstopMachine;
		enterByExternalEstopEntryPoint();
	}else{
		perror("Error in SubOperationErrorMachine got extEstop(val) != 1");
	}
}
void IdleMachine::intEstop(uint32_t val){
	if(val == 1){
		leavingState();
		new(this)SubEstopMachine;
		enterByDefaultEntryPoint();
	}else{
		perror("Error in SubOperationErrorMachine got intEstop(val) != 1");
	}
}
