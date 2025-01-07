/*
 * BaseStateRootMachine.cpp
 *
 *  Created on: 04.12.2024
 *      Author: philipp
 */

#include "BaseStateRootMachine.h"
#include "../subFsmOperationError/SubPseudoStartStateOperationError.h"
#include "../subFsmEstop/SubPseudoStartStateEstop.h"
#include "IdleMachine.h"
#include "../../util.h"


BaseStateRootMachine::~BaseStateRootMachine() {
    delete subStateMachineEstop;
    //delete subStateMachineCalibration;
    delete subStateMachineOperationError;
}

void BaseStateRootMachine::initSubStateMachines(){
    //init potential SubFSMs in SubFSMs (recursive)
    subStateMachineEstop = new SubPseudoStartStateEstop();
    subStateMachineEstop->initSubStateMachines();

    //subStateMachineCalibration = new SubPseudoStartStateCalibration();
    //subStateMachineCalibration->initSubStateMachines();

    subStateMachineOperationError = new SubPseudoStartStateOperationError();
    subStateMachineOperationError->initSubStateMachines();
}

void BaseStateRootMachine::setData(ContextMachineData *data){
    this->data = data;

    subStateMachineEstop->setData(data);
	//subStateMachineCalibration->setData(data);
	subStateMachineOperationError->setData(data);
}

void BaseStateRootMachine::setAction(ActionsMachine *action){
    this->action = action;

    subStateMachineEstop->setAction(action);
    //subStateMachineCalibration->setAction(action);
    subStateMachineOperationError->setAction(action);
}

void BaseStateRootMachine::enterViaPseudoStart(){
    //hier ggf auf Data ebene etwas initial setzen
    new(this) IdleMachine;
    enterByDefaultEntryPoint();   // Entry of initial state

}
