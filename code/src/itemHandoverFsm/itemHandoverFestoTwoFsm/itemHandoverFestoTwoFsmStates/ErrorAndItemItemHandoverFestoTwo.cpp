/*
 * ErrorAndItemItemHandoverFestoTwo.cpp
 *
 *  Created on: 11.12.2024
 *      Author: infwfn966
 */

#include "ErrorAndItemItemHandoverFestoTwo.h"
#include "WaitingErrorAndItemToAnswerItemHandoverFestoTwo.h"
#include "ErrorItemHandoverFestoTwo.h"
#include "ItemPresentItemHandoverFestoTwo.h"

void ErrorAndItemItemHandoverFestoTwo::leavingMsg(uint32_t val) {
	leavingState();
	new(this) ErrorItemHandoverFestoTwo;
	enterByDefaultEntryPoint();
}

void ErrorAndItemItemHandoverFestoTwo::extItemData(uint32_t val) {
	leavingState();
	data->itemPayload = *(ItemPayload*) &val;
	new(this) WaitingErrorAndItemToAnswerItemHandoverFestoTwo;
	enterByDefaultEntryPoint();
}

void ErrorAndItemItemHandoverFestoTwo::errorClr(uint32_t val) {
	leavingState();
	new(this) ItemPresentItemHandoverFestoTwo;
	enterByDefaultEntryPoint();
}
