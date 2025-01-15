/*
 * ErrorWhileInLightBarrier1FreeItemHandoverFestoTwo.cpp
 *
 *  Created on: 14.01.2025
 *      Author: pfks9
 */

#include "ErrorWhileInLightBarrier1FreeItemHandoverFestoTwo.h"
#include "ErrorItemHandoverFestoTwo.h"
#include "ItemPresentItemHandoverFestoTwo.h"


void ErrorWhileInLightBarrier1FreeItemHandoverFestoTwo::errorClr(uint32_t val) {
	leavingState();
	action->send(EXT_SYNC_BELT_CONT);
	action->send(EXT_ITEM_RC);
	action->stopSyncBelt();
	new(this)ItemPresentItemHandoverFestoTwo;
	enterByDefaultEntryPoint();
}



void ErrorWhileInLightBarrier1FreeItemHandoverFestoTwo::leavingMsg(uint32_t val) {
	leavingState();
	action->send(EXT_SYNC_BELT_CONT);
	action->send(EXT_ITEM_RC);
	action->stopSyncBelt();
	new(this)ErrorItemHandoverFestoTwo;
	enterByDefaultEntryPoint();
}
