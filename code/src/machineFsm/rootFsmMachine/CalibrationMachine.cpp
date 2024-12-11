/*
 * CalibrationMachine.cpp
 *
 *  Created on: 04.12.2024
 *      Author: pfks9
 */

#include "CalibrationMachine.h"
#include "IdleMachine.h"
#include "WaitingForConnectionEstMachine.h"
#include "SubEstopMachine.h"

void CalibrationMachine::entry(){
	action->send(CALIBRATION,1);
}

void CalibrationMachine::calibration(uint32_t val){
	if(val == 0){
		leavingState();
		new(this) IdleMachine;
		enterByDefaultEntryPoint();
	}
}

void CalibrationMachine::connectionLost(uint32_t val){
	leavingState();
	new(this)WaitingForConnectionEstMachine;
	enterByDefaultEntryPoint();
}
void CalibrationMachine::extEstop(uint32_t val){
	if(val == 1){
		leavingState();
		new(this)SubEstopMachine;
		enterByExternalEstopEntryPoint();
	}else{
		perror("Error in SubOperationErrorMachine got extEstop(val) != 1");
	}
}
void CalibrationMachine::intEstop(uint32_t val){
	if(val == 1){
		leavingState();
		new(this)SubEstopMachine;
		enterByDefaultEntryPoint();
	}else{
		perror("Error in SubOperationErrorMachine got intEstop(val) != 1");
	}
}
