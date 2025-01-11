/*
 * IdleItemHandoverFestoTwo.cpp
 *
 *  Created on: 11.12.2024
 *      Author: Paul
 */

#include "IdleItemHandoverFestoTwo.h"
#include "WaitingForItemItemHandoverFestoTwo.h"
#include "ErrorItemHandoverFestoTwo.h"
#include "WaitingForMachineRunningItemHandoverFestoTwo.h"

void IdleItemHandoverFestoTwo::extItemData(uint32_t val){
	/*
	leavingState();
	data->itemPayload = *(ItemPayload*) &val;
	action->send(EXT_ITEM_ACK);
	action->setStartBeltCount();
	action->send(MESSAGE_INIT_ITEM, data->itemPayload);
	new(this) WaitingForItemItemHandoverFestoTwo;
	enterByDefaultEntryPoint();
	*/

	leavingState();
	data->itemPayload = *(ItemPayload*) &val;
	new(this) WaitingForMachineRunningItemHandoverFestoTwo;
	enterByDefaultEntryPoint();
}

void IdleItemHandoverFestoTwo::errorValidateDistance(uint32_t val){
	transitionToErrorState(val);
}

void IdleItemHandoverFestoTwo::errorItemLost(uint32_t val){
	transitionToErrorState(val);
}

void IdleItemHandoverFestoTwo::errorUnexpectedEvent(uint32_t val){
	transitionToErrorState(val);
}

void IdleItemHandoverFestoTwo::errorSwitchedItem(uint32_t val){
	transitionToErrorState(val);
}

void IdleItemHandoverFestoTwo::errorSorting(uint32_t val){
	transitionToErrorState(val);
}

void IdleItemHandoverFestoTwo::errorStuckItem(uint32_t val){
	transitionToErrorState(val);
}

void IdleItemHandoverFestoTwo::errorTooHigh(uint32_t val){
	transitionToErrorState(val);
}

void IdleItemHandoverFestoTwo::transitionToErrorState(uint32_t val){
	leavingState();
	new(this) ErrorItemHandoverFestoTwo;
	enterByDefaultEntryPoint();
}

