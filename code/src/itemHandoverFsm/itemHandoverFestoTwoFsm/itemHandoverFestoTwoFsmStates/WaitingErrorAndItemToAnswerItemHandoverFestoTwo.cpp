/*
 * WaitingErrorAndItemToAnswerItemHandoverFestoTwo.cpp
 *
 *  Created on: 11.12.2024
 *      Author: infwfn966
 */

#include "WaitingErrorAndItemToAnswerItemHandoverFestoTwo.h"
#include "WaitingForErrorClrToAnswerItemHandoverFestoTwo.h"
#include "WaitingForItemGoneToAnswerItemHandoverFestoTwo.h"

void WaitingErrorAndItemToAnswerItemHandoverFestoTwo::leavingMsg(uint32_t val) {
	leavingState();
	new(this) WaitingForErrorClrToAnswerItemHandoverFestoTwo;
	enterByDefaultEntryPoint();
}

void WaitingErrorAndItemToAnswerItemHandoverFestoTwo::errorClr(uint32_t val) {
	leavingState();
	new(this) WaitingForItemGoneToAnswerItemHandoverFestoTwo;
	enterByDefaultEntryPoint();
}
