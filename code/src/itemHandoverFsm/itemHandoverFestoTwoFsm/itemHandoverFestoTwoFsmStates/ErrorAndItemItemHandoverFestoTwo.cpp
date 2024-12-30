/*
 * ErrorAndItemItemHandoverFestoTwo.cpp
 *
 *  Created on: 11.12.2024
 *      Author: infwfn966
 */

#include "ErrorAndItemItemHandoverFestoTwo.h"
#include "WaitingErrorAndItemToAnswerItemHandoverFestoTwo.h"

void ErrorAndItemItemHandoverFestoTwo::extItemData(uint32_t val) {
	leavingState();
	ItemPayload *receivedPayload = (ItemPayload*) val;
	data->itemPayload = (ItemPayload){receivedPayload->itemId, receivedPayload->itemType, receivedPayload->height};
	new(this) WaitingErrorAndItemToAnswerItemHandoverFestoTwo;
	enterByDefaultEntryPoint();
}
