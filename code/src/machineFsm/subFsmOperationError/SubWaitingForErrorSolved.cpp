/*
 * SubWaitingForErrorSolved.cpp
 *
 *  Created on: 04.12.2024
 *      Author: pfks9
 */

#include "SubWaitingForErrorSolved.h"
#include "SubWaitingForResetToContinueDetectable.h"

void SubWaitingForErrorSolved::entry() {
	action->lampsShowWaitingErrorSolved();
	// here no setRepeatingTimer(); because timer still running from SubWaitingForErrorSolved!!
}


TriggerProcessingState SubWaitingForErrorSolved::timerEvent(uint32_t val){
	if(action->checkErrorSolved(data->errorPayload)){
		action->stopRepeatingTimer();
		action->lampsShowWaitingResetConinue();
		leavingState();
		new(this) SubWaitingForResetToContinueDetectable;
		enterByDefaultEntryPoint();
	}
	return TriggerProcessingState::consumed;
}

