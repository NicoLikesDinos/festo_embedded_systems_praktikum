/*
 * SubWaitingForResetToContinueDetectable.cpp
 *
 *  Created on: 04.12.2024
 *      Author: pfks9
 */

#include "SubWaitingForResetToContinueDetectable.h"
#include "SubPseudoEndStateOperationError.h"

void SubWaitingForResetToContinueDetectable::entry() {
	action->deleteItem(data->errorPayload);
	}

TriggerProcessingState SubWaitingForResetToContinueDetectable::resetShort(uint32_t val) {
    leavingState();
    action->lampsShowErrorClr();
    action->send(ERROR_CLR);
    new(this) SubPseudoEndStateOperationError;
    enterByDefaultEntryPoint();
    return TriggerProcessingState::endstatereached;
}
