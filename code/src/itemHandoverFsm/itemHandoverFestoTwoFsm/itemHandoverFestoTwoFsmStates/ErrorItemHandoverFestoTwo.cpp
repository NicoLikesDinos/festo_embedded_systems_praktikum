/*
 * ErrorItemHandoverFestoTwo.cpp
 *
 *  Created on: 11.12.2024
 *      Author: Paul
 */

#include "ErrorItemHandoverFestoTwo.h"
#include "IdleItemHandoverFestoTwo.h"
#include "WaitingForErrorClrToAnswerItemHandoverFestoTwo.h"

void ErrorItemHandoverFestoTwo::errorClr(uint32_t val){
	leavingState();
	new(this) IdleItemHandoverFestoTwo;
	enterByDefaultEntryPoint();
}

void ErrorItemHandoverFestoTwo::extItemData(uint32_t val){
	leavingState();
	ItemPayload *receivedPayload = (ItemPayload*) val;
	data->itemPayload = (ItemPayload){receivedPayload->itemId, receivedPayload->itemType, receivedPayload->height};
	new(this) WaitingForErrorClrToAnswerItemHandoverFestoTwo;
	enterByDefaultEntryPoint();
}
