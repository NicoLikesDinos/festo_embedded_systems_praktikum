/*
 * ErrorWhileInLightBarrier1ItemHandoverFestoTwo.cpp
 *
 *  Created on: 11.12.2024
 *      Author: infwfn966
 */

#include "ErrorWhileInLightBarrier1ItemHandoverFestoTwo.h"
#include "InLightBarrier1ItemHandoverFestoTwo.h"
#include "ErrorWhileInLightBarrier1FreeItemHandoverFestoTwo.h"
#include "ErrorItemHandoverFestoTwo.h"

void ErrorWhileInLightBarrier1ItemHandoverFestoTwo::errorClr(uint32_t val) {
	leavingState();
	action->send(EXT_SYNC_BELT_CONT);
	new(this) InLightBarrier1ItemHandoverFestoTwo;
	enterByDefaultEntryPoint();
}

void ErrorWhileInLightBarrier1ItemHandoverFestoTwo::running(uint32_t val) {
	leavingState();
	action->send(EXT_SYNC_BELT_CONT);
	new(this) InLightBarrier1ItemHandoverFestoTwo;
	enterByDefaultEntryPoint();
}

void ErrorWhileInLightBarrier1ItemHandoverFestoTwo::lb1(uint32_t val) {
	leavingState();
	new(this) ErrorWhileInLightBarrier1FreeItemHandoverFestoTwo;
	enterByDefaultEntryPoint();
}

void ErrorWhileInLightBarrier1ItemHandoverFestoTwo::leavingMsg(uint32_t val) {
	leavingState();
	action->send(EXT_SYNC_BELT_CONT);
	action->send(EXT_ITEM_RC);
	action->stopSyncBelt();
	new(this)ErrorItemHandoverFestoTwo;
	enterByDefaultEntryPoint();
}
