/*
 * ItemPresentItemHandoverFestoTwo.cpp
 *
 *  Created on: 11.12.2024
 *      Author: infwfn966
 */

#include "ItemPresentItemHandoverFestoTwo.h"
#include "ErrorAndItemItemHandoverFestoTwo.h"
#include "IdleItemHandoverFestoTwo.h"
#include "WaitingForItemGoneToAnswerItemHandoverFestoTwo.h"

void ItemPresentItemHandoverFestoTwo::leavingMsg(uint32_t val){
	leavingState();
	new(this) IdleItemHandoverFestoTwo;
	enterByDefaultEntryPoint();
}

void ItemPresentItemHandoverFestoTwo::extItemData(uint32_t val) {
	leavingState();
	ItemPayload *receivedPayload = (ItemPayload*) val;
	data->itemPayload = (ItemPayload){receivedPayload->itemId, receivedPayload->itemType, receivedPayload->height};
	new(this) WaitingForItemGoneToAnswerItemHandoverFestoTwo;
	enterByDefaultEntryPoint();
}

void ItemPresentItemHandoverFestoTwo::errorValidateDistance(uint32_t val){
	transitionToErrorState(val);
}

void ItemPresentItemHandoverFestoTwo::errorItemLost(uint32_t val){
	transitionToErrorState(val);
}

void ItemPresentItemHandoverFestoTwo::errorUnexpectedEvent(uint32_t val){
	transitionToErrorState(val);
}

void ItemPresentItemHandoverFestoTwo::errorSwitchedItem(uint32_t val){
	transitionToErrorState(val);
}

void ItemPresentItemHandoverFestoTwo::errorSorting(uint32_t val){
	transitionToErrorState(val);
}

void ItemPresentItemHandoverFestoTwo::errorStuckItem(uint32_t val){
	transitionToErrorState(val);
}

void ItemPresentItemHandoverFestoTwo::errorTooHigh(uint32_t val){
	transitionToErrorState(val);
}

void ItemPresentItemHandoverFestoTwo::transitionToErrorState(uint32_t val){
	leavingState();
	new(this) ErrorAndItemItemHandoverFestoTwo;
	enterByDefaultEntryPoint();
}
