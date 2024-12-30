/*
 * WaitingForErrorClrToAnswerItemHandoverFestoTwo.cpp
 *
 *  Created on: 11.12.2024
 *      Author: infwfn966
 */

#include "WaitingForErrorClrToAnswerItemHandoverFestoTwo.h"
#include "WaitingForItemItemHandoverFestoTwo.h"

void WaitingForErrorClrToAnswerItemHandoverFestoTwo::errorClr(uint32_t val){
	leavingState();
	action->send(EXT_ITEM_ACK);
	action->setStartBeltCount();
	new(this) WaitingForItemItemHandoverFestoTwo;
	enterByDefaultEntryPoint();
}
