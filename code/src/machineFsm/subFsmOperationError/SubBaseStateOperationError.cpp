/*
 * SubBaseStateOperationError.cpp
 *
 *  Created on: 04.12.2024
 *      Author: pfks9
 */

#include "SubBaseStateOperationError.h"
#include "SubWaitingForFirstResetDetectable.h"
#include "SubWaitingForFirstResetNonDetect.h"

SubBaseStateOperationError::SubBaseStateOperationError()
: data(nullptr), action(nullptr) {
}

SubBaseStateOperationError::~SubBaseStateOperationError() {
}

void SubBaseStateOperationError::enterViaPseudoStart(uint32_t val){
    // entry to state machine
	data->errorPayload = *(ErrorPayload*)&val;
	if(data->errorPayload.position != ErrorPayload::UNKNOWN){
		new(this) SubWaitingForFirstResetDetectable;
	}else if(data->errorPayload.position < ErrorPayload::MAX_VAL_POSITIONS){
		new(this) SubWaitingForFirstResetNonDetect;
	}else{
		perror("Unexpected for ErrorPayload Position");
	}
    // Action
    enterByDefaultEntryPoint();              // Entry of initial state
}

