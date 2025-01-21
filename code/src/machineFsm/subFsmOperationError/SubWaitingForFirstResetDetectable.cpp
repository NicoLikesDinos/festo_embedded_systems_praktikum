/*
 * SubWaitingForFirstResetDetectable.cpp
 *
 *  Created on: 04.12.2024
 *      Author: pfks9
 */

#include "SubWaitingForFirstResetDetectable.h"
#include "SubWaitingForErrorSolved.h"
#include "SubWaitingForResetToContinueDetectable.h"


void SubWaitingForFirstResetDetectable::entry() {
	action->lampsShowWaitingForFirstReset();
	action->setRepeatingTimer();
	action->deleteItem(data->errorPayload);
	switch(data->errorPayload.position){
		case ErrorPayload::LB1:
			OUTPUT("please clear LB1")
			break;
		case ErrorPayload::LB2:
			OUTPUT("please clear LB2")
			break;
		case ErrorPayload::LB3:
			OUTPUT("please clear LB3")
			break;
		case ErrorPayload::LB4:
			OUTPUT("please clear LB4")
			break;
		case ErrorPayload::METAL_DETECTOR:
			OUTPUT("please clear Metal Detector")
			break;
		case ErrorPayload::HEIGHT_SENSOR:
			OUTPUT("please clear Height Sensor")
			break;
		default:
			break;
		}
}

TriggerProcessingState SubWaitingForFirstResetDetectable::resetShort(uint32_t val) {
    leavingState();
    new(this) SubWaitingForErrorSolved;
    enterByDefaultEntryPoint();
    return TriggerProcessingState::consumed;
}

TriggerProcessingState SubWaitingForFirstResetDetectable::timerEvent(uint32_t val){
	if(action->checkErrorSolved(data->errorPayload)){
		action->stopRepeatingTimer();
		action->lampsShowSolvedNoReset();
		leavingState();
		new(this) SubWaitingForResetToContinueDetectable;
		enterByDefaultEntryPoint();
	}
	return TriggerProcessingState::consumed;
}
