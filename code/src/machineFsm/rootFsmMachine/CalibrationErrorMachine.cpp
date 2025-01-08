/*
 * CalibrationErrorMachine.cpp
 *
 *  Created on: 04.12.2024
 *      Author: pfks9
 */

#include "CalibrationErrorMachine.h"
#include "IdleMachine.h"
#include "WaitingForConnectionEstMachine.h"
#include "SubEstopMachine.h"

void CalibrationErrorMachine::entry(){
	action->lampsShowCalibrationError();
	LOG("[MachineFSM]: entered CalibrationError")
}

void CalibrationErrorMachine::exit(){
	action->lampsShowCalibrationErrClr();
}


void CalibrationErrorMachine::resetShort(uint32_t val){
	leavingState();
	new(this)IdleMachine;
	enterByDefaultEntryPoint();
}

void CalibrationErrorMachine::connectionLost(uint32_t val){
	leavingState();
	new(this)WaitingForConnectionEstMachine;
	enterByDefaultEntryPoint();
}
void CalibrationErrorMachine::extEstop(uint32_t val){
	if(val == 1){
		leavingState();
		new(this)SubEstopMachine;
		enterByExternalEstopEntryPoint();
	}else{
		perror("Error in SubOperationErrorMachine got extEstop(val) != 1");
	}
}
void CalibrationErrorMachine::intEstop(uint32_t val){
	if(val == 1){
		leavingState();
		new(this)SubEstopMachine;
		enterByDefaultEntryPoint();
	}else{
		perror("Error in SubOperationErrorMachine got intEstop(val) != 1");
	}
}
