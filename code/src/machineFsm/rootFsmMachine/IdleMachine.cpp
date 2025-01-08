/*
 * IdleMachine.cpp
 *
 *  Created on: 04.12.2024
 *      Author: pfks9
 */

#include "IdleMachine.h"
#include "WaitingForConnectionEstMachine.h"
#include "SubEstopMachine.h"
#include "CalibrationMachine.h"
#include "RunningMachine.h"
#include "CalibrationErrorMachine.h"
#include "../../context/LightContext.h"

void IdleMachine::entry(){
	action->send(PAUSE);
	action->send(SET_LIGHT, LIGHT_IDLE);
	LOG("[MachineFSM]: entered IDLE")

}

void IdleMachine::startLong(uint32_t val){
	LOG("[MachineFSM]: entering CALibration from Idle")
	leavingState();
	new(this) CalibrationMachine;
	enterByDefaultEntryPoint();
}

void IdleMachine::startShort(uint32_t val){
	leavingState();

	if(action->checkCalibrationData()){
		LOG("[MachineFSM]: entering RUNning from Idle")
		action->setBeltFactor();
		new(this) RunningMachine;
	}else{
		LOG("[MachineFSM]: entering CAL ERR from Idle")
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
