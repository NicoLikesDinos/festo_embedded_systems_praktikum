/*
 * WaitingForItemItemHandoverFestoTwo.cpp
 *
 *  Created on: 11.12.2024
 *      Author: infwfn966
 */

#include "WaitingForItemItemHandoverFestoTwo.h"
#include "IdleItemHandoverFestoTwo.h"
#include "InLightBarrier1ItemHandoverFestoTwo.h"
#include "WaitingForErrorClrWhileTransferItemHandoverFestoTwo.h"

void WaitingForItemItemHandoverFestoTwo::entry() {
    action->setPotentialDistanceTimer();
}
void WaitingForItemItemHandoverFestoTwo::exit() {
    action->deletePotentialDistanceTimer();
}

void WaitingForItemItemHandoverFestoTwo::timerEvent(uint32_t val) {
	LOG("[WaitingForItem]::timerEvent")
	leavingState();
	if (action->checkPotentialDistance()){
		new(this) WaitingForItemItemHandoverFestoTwo;
		enterByDefaultEntryPoint();
	}else{
		ErrorPayload itemLostPayload;
		itemLostPayload.itemID = data->itemPayload.itemId;
		action->send(ERROR_ITEM_LOST, itemLostPayload);
		action->send(EXT_TRANSFER_LOST, itemLostPayload);
		action->stopSyncBelt();
		new(this) IdleItemHandoverFestoTwo;
		enterByDefaultEntryPoint();
	}
}

void WaitingForItemItemHandoverFestoTwo::lb1(uint32_t val) {
	LOG("[WaitingForItem]::lb1 val: " << val)

	if (val == 1){
		leavingState();
		new(this) InLightBarrier1ItemHandoverFestoTwo;
		enterByDefaultEntryPoint();
	}
}

void WaitingForItemItemHandoverFestoTwo::extMtrSpdChange(uint32_t val) {
	LOG("[WaitingForItem]::extMtrSpdChange val: " << val)
	leavingState();
	action->syncBelt((BeltSpeedMessage::BeltSpeed) val);
	new(this) WaitingForItemItemHandoverFestoTwo;
	enterByDefaultEntryPoint();
}

void WaitingForItemItemHandoverFestoTwo::errorValidateDistance(uint32_t val) {
	transitionToWaitingForErrorClrWhileTransferItemHandoverFestoTwo(val);
}

void WaitingForItemItemHandoverFestoTwo::errorUnexpectedEvent(uint32_t val) {
	transitionToWaitingForErrorClrWhileTransferItemHandoverFestoTwo(val);
}

void WaitingForItemItemHandoverFestoTwo::errorSwitchedItem(uint32_t val) {
	transitionToWaitingForErrorClrWhileTransferItemHandoverFestoTwo(val);
}

void WaitingForItemItemHandoverFestoTwo::errorSorting(uint32_t val) {
	transitionToWaitingForErrorClrWhileTransferItemHandoverFestoTwo(val);
}

void WaitingForItemItemHandoverFestoTwo::errorStuckItem(uint32_t val) {
	transitionToWaitingForErrorClrWhileTransferItemHandoverFestoTwo(val);
}

void WaitingForItemItemHandoverFestoTwo::errorTooHigh(uint32_t val) {
	transitionToWaitingForErrorClrWhileTransferItemHandoverFestoTwo(val);
}

void WaitingForItemItemHandoverFestoTwo::pause(uint32_t val) {
	transitionToWaitingForErrorClrWhileTransferItemHandoverFestoTwo(val);
}

void WaitingForItemItemHandoverFestoTwo::transitionToWaitingForErrorClrWhileTransferItemHandoverFestoTwo(uint32_t val) {
	leavingState();
	action->send(EXT_SYNC_BELT_STOP);
	new(this) WaitingForErrorClrWhileTransferItemHandoverFestoTwo;
	enterByDefaultEntryPoint();
}
