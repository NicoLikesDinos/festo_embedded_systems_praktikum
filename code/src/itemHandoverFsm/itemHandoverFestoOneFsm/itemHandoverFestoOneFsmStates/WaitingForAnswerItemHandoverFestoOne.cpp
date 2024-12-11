/*
 *  WaitingForAnswerItemHandoverFestoOne.cpp
 *
 *  Created on: 09.12.2024
 *  Author: Paul
 */

#include "WaitingForAnswerItemHandoverFestoOne.h"
#include "IdleItemHandoverFestoOne.h"
#include "PublishSpeedItemHandoverFestoOne.h"

void WaitingForAnswerItemHandoverFestoOne::estopClear(uint32_t val){
	leavingState();
	new(this) IdleItemHandoverFestoOne;
	enterByDefaultEntryPoint();
}

void WaitingForAnswerItemHandoverFestoOne::resetMachine(uint32_t val){
	leavingState();
	new(this) IdleItemHandoverFestoOne;
	enterByDefaultEntryPoint();
}

void WaitingForAnswerItemHandoverFestoOne::extItemAck(uint32_t val){
	leavingState();
	new(this) PublishSpeedItemHandoverFestoOne;
	enterByDefaultEntryPoint();
}
