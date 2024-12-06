/*
 * SubWaitingForResetToContinueDetectable.cpp
 *
 *  Created on: 04.12.2024
 *      Author: pfks9
 */

#include "SubWaitingForResetToContinueDetectable.h"

void SubWaitingForResetToContinueDetectable::entry() {
	action->deleteItem(data->errorPayload);
	}

TriggerProcessingState SubWaitingForResetToContinueDetectable::resetShort(uint32_t val) {
    leavingState();
    action->lampsShowErrorClr();
    action->send(Event::ERROR_CLR);
    new(this) SubPseudoEndStateOperationError;
    enterByDefaultEntryPoint();
    return TriggerProcessingState::endstatereached;
}
