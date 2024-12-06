/*
 * SubBaseStateOperationError.cpp
 *
 *  Created on: 04.12.2024
 *      Author: pfks9
 */

#include "SubBaseStateOperationError.h"
#include "../../Events.h"


SubBaseStateOperationError::~SubBaseStateOperationError() {
}

void SubBaseStateOperationError::enterViaPseudoStart(uint32_t val){
    // entry to state machine
	data->errorPayload = (ErrorPayload)val;
	if(data->errorPayload.position != ErrorPayload::UNKNOWN){
		new(this) SubWaitingForFirstResetDetectable;
	}else if(data->errorPayload.position < ErrorPayload::MAX_VAL_POSITIONS){
		new(this) SubWaitingForFirstResetNonDetect;
	}else{
		perror("Unexpected for ErrorPayload Position");
	}
    // Action
    //new(this) Initioan;
    enterByDefaultEntryPoint();              // Entry of initial state
}


TriggerProcessingState SubBaseStateOperationError::tick(){
    cout << "SubBase::tick called" << endl;

    if(!isPseudoEndState()) {  // cannot be in pseude start state so only check on pseudo end state
        // self transition on all states
        leavingState();
        // Transition action
        enterViaDeepHistory();
        return TriggerProcessingState::consumed;
    } else {
        return TriggerProcessingState::pending;
    }
}
