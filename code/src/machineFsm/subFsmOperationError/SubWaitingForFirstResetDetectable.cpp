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
