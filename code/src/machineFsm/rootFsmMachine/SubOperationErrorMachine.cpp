/*
 * SubOperationErrorMachine.cpp
 *
 *  Created on: 04.12.2024
 *      Author: pfks9
 */

#include "SubOperationErrorMachine.h"
#include "RunningMachine.h"
#include "WaitingForConnectionEstMachine.h"
#include "SubEstopMachine.h"

void SubOperationErrorMachine::entry(){
	LOG("[MachineFSM]: entered OperationERROR")
}

void SubOperationErrorMachine::enterByDefaultEntryPoint(uint32_t val){
	entry();
	subStateMachineOperationError->enterViaPseudoStart(val);
}

void SubOperationErrorMachine::enterByDefaultEntryPoint(){
	entry();
}

void SubOperationErrorMachine::handleDefaultExit(const TriggerProcessingState &processingstate) {
    // Alternative: Check sub state machine is in endstate, maybe saver.
    if (processingstate == TriggerProcessingState::endstatereached) {
        // leavingState();         // not needed, as sub-state machine cannot act anymore.
    	subStateMachineOperationError->exit();   // just call own exit.
        new(this) RunningMachine;
        enterByDefaultEntryPoint();
    }
}

void SubOperationErrorMachine::leavingState() {
	subStateMachineOperationError->leavingState();
    exit();
}

void SubOperationErrorMachine::connectionLost(uint32_t val){

	TriggerProcessingState processingstate = subStateMachineOperationError->connectionLost(val);

	// check on end state has priority
	if (processingstate == TriggerProcessingState::pending) {
		leavingState();
		new(this) WaitingForConnectionEstMachine;
		enterByDefaultEntryPoint();
	}else{
		perror("Error in SubOperationErrorMachine got connectionLost but used internally");
	}
}

void SubOperationErrorMachine::extEstop(uint32_t val){
	if(val == 1){

	    TriggerProcessingState processingstate = subStateMachineOperationError->extEstop(val);

	    // check on end state has priority
	    if (processingstate == TriggerProcessingState::pending) {
	        leavingState();
	        new(this) SubEstopMachine;
	        enterByExternalEstopEntryPoint();
	    }else{
	    	perror("Error in SubOperationErrorMachine got extEstop but used internally");
	    }
	}else{
		perror("Error in SubOperationErrorMachine got extEstop(val) != 1");
	}
}

void SubOperationErrorMachine::intEstop(uint32_t val){
	if(val == 1){

	    TriggerProcessingState processingstate = subStateMachineOperationError->extEstop(val);

	    // check on end state has priority
	    if (processingstate == TriggerProcessingState::pending) {
	        leavingState();
	        new(this) SubEstopMachine;
	        enterByDefaultEntryPoint();
	    }else{
	    	perror("Error in SubOperationErrorMachine got intEstop but used internally");
	    }
	}else{
		perror("Error in SubOperationErrorMachine got intEstop(val) != 1");
	}
}

void SubOperationErrorMachine::resetShort(uint32_t val) {
    TriggerProcessingState processingstate = subStateMachineOperationError->resetShort(val);
    handleDefaultExit(processingstate);
}

void SubOperationErrorMachine::timerEvent(uint32_t val) {

    TriggerProcessingState processingstate = subStateMachineOperationError->timerEvent(val);
    handleDefaultExit(processingstate);
}
