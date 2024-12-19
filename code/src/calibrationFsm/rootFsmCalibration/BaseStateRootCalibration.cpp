/*
 * BaseStateRootCalibration.cpp
 *
 *  Created on: 13.12.2024
 *      Author: pfks9
 */

#include "BaseStateRootCalibration.h"
#include "IdleCalibration.h"
#include "../subFsmCalibration/SubPseudoStartStateCalibration.h"


BaseStateRootCalibration::~BaseStateRootCalibration() {
	delete subStateMachineCalibration;
}

void BaseStateRootCalibration::initSubStateMachines(){

	subStateMachineCalibration = new SubPseudoStartStateCalibration();
	subStateMachineCalibration->initSubStateMachines();
}

void BaseStateRootCalibration::setData(ContextCalibrationData *data){
	this->data = data;

	subStateMachineCalibration->setData(data);
}

void BaseStateRootCalibration::setAction(ActionsCalibration *action){
	this->action = action;

	subStateMachineCalibration->setAction(action);
}

void BaseStateRootCalibration::enterViaPseudoStart(){
	new(this) IdleCalibration;
	enterByDefaultEntryPoint();
}

