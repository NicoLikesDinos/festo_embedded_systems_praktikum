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
	new(this) WaitingForAnswerItemHandoverFestoOne;
	enterByDefaultEntryPoint();
}
