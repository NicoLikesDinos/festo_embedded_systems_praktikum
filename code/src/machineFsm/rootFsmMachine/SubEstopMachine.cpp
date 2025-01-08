/*
 * SubEstopMachine.cpp
 *
 *  Created on: 04.12.2024
 *      Author: pfks9
 */

#include "SubEstopMachine.h"
#include "WaitingForConnectionEstMachine.h"
#include "IdleMachine.h"

void SubEstopMachine::entry() {
	LOG("[MachineFSM]: entered ESTOP")
}

void SubEstopMachine::enterByDefaultEntryPoint(){
	entry();
	subStateMachineEstop->enterViaPseudoStart();
}

void SubEstopMachine::enterByConEstEntryPoint(){
	entry();
	subStateMachineEstop->enterByConEstEntryPoint();
}

void SubEstopMachine::enterByExternalEstopEntryPoint(){
	entry();
	subStateMachineEstop->enterByExternalEstopEntryPoint();
}

void SubEstopMachine::handleDefaultExit(const TriggerProcessingState &processingstate) {
    // Alternative: Check sub state machine is in endstate, maybe safer.
    if (processingstate == TriggerProcessingState::endstatereached) {
        // leavingState();         // not needed, as sub-state machine cannot act anymore.
    	subStateMachineEstop->exit();   // just call own exit.
        new(this) IdleMachine;
        enterByDefaultEntryPoint();
    }
}

void SubEstopMachine::leavingState() {
	subStateMachineEstop->leavingState();
    exit();
}

void SubEstopMachine::connectionLost(uint32_t val){

	TriggerProcessingState processingstate = subStateMachineEstop->connectionLost(val);

	// check on end state has priority
	if (processingstate == TriggerProcessingState::pending) {
		leavingState();
		new(this) WaitingForConnectionEstMachine;
		enterByDefaultEntryPoint();
	}else{
		perror("Error in SubEstopMachine: got connectionLost but used internally");
	}
}

void SubEstopMachine::extEstop(uint32_t val){
	TriggerProcessingState processingstate = subStateMachineEstop->extEstop(val);
	handleDefaultExit(processingstate);
}

void SubEstopMachine::intEstop(uint32_t val){
	TriggerProcessingState processingstate = subStateMachineEstop->intEstop(val);
	handleDefaultExit(processingstate);
}

void SubEstopMachine::extEstopReset(uint32_t val){
	TriggerProcessingState processingstate = subStateMachineEstop->extEstopReset(val);
	handleDefaultExit(processingstate);
}

void SubEstopMachine::resetShort(uint32_t val) {
    TriggerProcessingState processingstate = subStateMachineEstop->resetShort(val);
    handleDefaultExit(processingstate);
}

void SubEstopMachine::timerEvent(uint32_t val) {
    TriggerProcessingState processingstate = subStateMachineEstop->timerEvent(val);
    handleDefaultExit(processingstate);
}
