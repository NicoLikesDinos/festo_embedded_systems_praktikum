/*
 * InLightBarrier1ItemHandoverFestoTwo.cpp
 *
 *  Created on: 11.12.2024
 *      Author: infwfn966
 */

#include "InLightBarrier1ItemHandoverFestoTwo.h"
#include "ItemPresentItemHandoverFestoTwo.h"
#include "ErrorWhileInLightBarrier1ItemHandoverFestoTwo.h"

void InLightBarrier1ItemHandoverFestoTwo::lb1(uint32_t val) {
	if (val == 0){
		leavingState();
		action->send(EXT_ITEM_RC);
		action->stopSyncBelt();
		new(this) ItemPresentItemHandoverFestoTwo;
		enterByDefaultEntryPoint();
	}
}

void InLightBarrier1ItemHandoverFestoTwo::extMtrSpdChange(uint32_t val) {
	leavingState();
	action->syncBelt((BeltSpeedMessage::BeltSpeed) val);
	new(this) InLightBarrier1ItemHandoverFestoTwo;
	enterByDefaultEntryPoint();
}

void InLightBarrier1ItemHandoverFestoTwo::errorItemLost(uint32_t val) {
	transitionToErrorWhileInLightBarrier1ItemHandoverFestoTwo(val);
}

void InLightBarrier1ItemHandoverFestoTwo::errorUnexpectedEvent(uint32_t val) {
	transitionToErrorWhileInLightBarrier1ItemHandoverFestoTwo(val);
}

void InLightBarrier1ItemHandoverFestoTwo::errorSwitchedItem(uint32_t val) {
	transitionToErrorWhileInLightBarrier1ItemHandoverFestoTwo(val);
}

void InLightBarrier1ItemHandoverFestoTwo::errorSorting(uint32_t val) {
	transitionToErrorWhileInLightBarrier1ItemHandoverFestoTwo(val);
}

void InLightBarrier1ItemHandoverFestoTwo::errorStuckItem(uint32_t val) {
	transitionToErrorWhileInLightBarrier1ItemHandoverFestoTwo(val);
}

void InLightBarrier1ItemHandoverFestoTwo::errorTooHigh(uint32_t val) {
	transitionToErrorWhileInLightBarrier1ItemHandoverFestoTwo(val);
}

void InLightBarrier1ItemHandoverFestoTwo::pause(uint32_t val) {
	transitionToErrorWhileInLightBarrier1ItemHandoverFestoTwo(val);
}

void InLightBarrier1ItemHandoverFestoTwo::transitionToErrorWhileInLightBarrier1ItemHandoverFestoTwo(uint32_t val) {
	leavingState();
	action->send(EXT_SYNC_BELT_STOP);
	new(this) ErrorWhileInLightBarrier1ItemHandoverFestoTwo;
	enterByDefaultEntryPoint();
}
