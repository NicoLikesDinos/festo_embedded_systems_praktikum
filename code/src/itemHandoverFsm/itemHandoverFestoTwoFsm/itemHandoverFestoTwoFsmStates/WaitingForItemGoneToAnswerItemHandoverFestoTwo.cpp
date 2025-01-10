/*
 * WaitingForItemGoneToAnswerItemHandoverFestoTwo.cpp
 *
 *  Created on: 11.12.2024
 *      Author: infwfn966
 */

#include "WaitingForItemGoneToAnswerItemHandoverFestoTwo.h"
#include "WaitingErrorAndItemToAnswerItemHandoverFestoTwo.h"
#include "WaitingForItemItemHandoverFestoTwo.h"
#include "WaitingForMachineRunningItemHandoverFestoTwo.h"

void WaitingForItemGoneToAnswerItemHandoverFestoTwo::leavingMsg(uint32_t val){
	/*
	leavingState();
	action->send(EXT_ITEM_ACK);
	action->setStartBeltCount();
	action->send(MESSAGE_INIT_ITEM, data->itemPayload);
	new(this) WaitingForItemItemHandoverFestoTwo;
	enterByDefaultEntryPoint();
	*/

	leavingState();
	new(this) WaitingForMachineRunningItemHandoverFestoTwo;
	enterByDefaultEntryPoint();
}

void WaitingForItemGoneToAnswerItemHandoverFestoTwo::errorValidateDistance(uint32_t val){
	transitionToErrorState(val);
}

void WaitingForItemGoneToAnswerItemHandoverFestoTwo::errorItemLost(uint32_t val){
	transitionToErrorState(val);
}

void WaitingForItemGoneToAnswerItemHandoverFestoTwo::errorUnexpectedEvent(uint32_t val){
	transitionToErrorState(val);
}

void WaitingForItemGoneToAnswerItemHandoverFestoTwo::errorSwitchedItem(uint32_t val){
	transitionToErrorState(val);
}

void WaitingForItemGoneToAnswerItemHandoverFestoTwo::errorSorting(uint32_t val){
	transitionToErrorState(val);
}

void WaitingForItemGoneToAnswerItemHandoverFestoTwo::errorStuckItem(uint32_t val){
	transitionToErrorState(val);
}

void WaitingForItemGoneToAnswerItemHandoverFestoTwo::errorTooHigh(uint32_t val){
	transitionToErrorState(val);
}

void WaitingForItemGoneToAnswerItemHandoverFestoTwo::transitionToErrorState(uint32_t val){
	leavingState();
	new(this) WaitingErrorAndItemToAnswerItemHandoverFestoTwo;
	enterByDefaultEntryPoint();
}
