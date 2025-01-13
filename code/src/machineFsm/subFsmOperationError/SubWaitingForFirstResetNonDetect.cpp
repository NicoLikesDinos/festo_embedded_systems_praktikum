/*
 * SubWaitingForFirstResetNonDetect.cpp
 *
 *  Created on: 04.12.2024
 *      Author: pfks9
 */

#include "SubWaitingForFirstResetNonDetect.h"
#include "SubWaitingForResetToContinueNonDetect.h"


void SubWaitingForFirstResetNonDetect::entry() {
	action->lampsShowWaitingForFirstReset();
	action->deleteItem(data->errorPayload);
}

TriggerProcessingState SubWaitingForFirstResetNonDetect::resetShort(uint32_t val) {
    leavingState();
    new(this) SubWaitingForResetToContinueNonDetect;
    enterByDefaultEntryPoint();
    return TriggerProcessingState::consumed;
}
