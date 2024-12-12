/*
 * ErrorAndItemItemHandoverFestoTwo.cpp
 *
 *  Created on: 11.12.2024
 *      Author: infwfn966
 */

#include "ErrorAndItemItemHandoverFestoTwo.h"
#include "WaitingErrorAndItemToAnswerItemHandoverFestoTwo.h"

void ErrorAndItemItemHandoverFestoTwo::extItemData(uint32_t val) {
	leavingState();
	new(this) WaitingErrorAndItemToAnswerItemHandoverFestoTwo;
	enterByDefaultEntryPoint();
}
