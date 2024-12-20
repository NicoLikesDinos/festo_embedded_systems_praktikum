/*
 *  ItemHandoverFestoOne.cpp
 *
 *  Created on: 09.12.2024
 *  Author: Paul
 */

#include "IdleItemHandoverFestoOne.h"
#include "WaitingForAnswerItemHandoverFestoOne.h"

void IdleItemHandoverFestoOne::endBeltMsg(uint32_t val){
	leavingState();
	// TODO forward item data to festo 2 via event:
	action->send(EXT_ITEM_DATA, val);
	new(this) WaitingForAnswerItemHandoverFestoOne;
	enterByDefaultEntryPoint();
}
