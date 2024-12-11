/*
 * SubWaitingForResetToContinueNonDetect.cpp
 *
 *  Created on: 04.12.2024
 *      Author: pfks9
 */

#include "SubWaitingForResetToContinueNonDetect.h"
#include "SubPseudoEndStateOperationError.h"


void SubWaitingForResetToContinueNonDetect::entry() {
	action->lampsShowWaitingResetConinue();
	action->deleteItem(data->errorPayload);
	}

TriggerProcessingState SubWaitingForResetToContinueNonDetect::resetShort(uint32_t val) {
    leavingState();
    action->lampsShowErrorClr();
    action->send(ErrorEvents::ERROR_CLR);
    new(this) SubPseudoEndStateOperationError;
    enterByDefaultEntryPoint();
    return TriggerProcessingState::endstatereached;
}
