/*
 * WaitingForErrorClrWhileTransferItemHandoverFestoTwo.cpp
 *
 *  Created on: 11.12.2024
 *      Author: infwfn966
 */

#include "WaitingForErrorClrWhileTransferItemHandoverFestoTwo.h"
#include "WaitingForItemItemHandoverFestoTwo.h"

void WaitingForErrorClrWhileTransferItemHandoverFestoTwo::errorClr(uint32_t val) {
	leavingState();
	action->send(EXT_SYNC_BELT_CONT);
	new(this) WaitingForItemItemHandoverFestoTwo;
	enterByDefaultEntryPoint();
}

void WaitingForErrorClrWhileTransferItemHandoverFestoTwo::running(uint32_t val) {
	leavingState();
	action->send(EXT_SYNC_BELT_CONT);
	new(this) WaitingForItemItemHandoverFestoTwo;
	enterByDefaultEntryPoint();
}
