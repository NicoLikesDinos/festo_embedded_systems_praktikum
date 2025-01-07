/*
 *  WaitingForAnswerItemHandoverFestoOne.cpp
 *
 *  Created on: 09.12.2024
 *  Author: Paul
 */

#include "WaitingForAnswerItemHandoverFestoOne.h"
#include "IdleItemHandoverFestoOne.h"
#include "PublishSpeedItemHandoverFestoOne.h"
#include "../../../global.h"

void WaitingForAnswerItemHandoverFestoOne::entry(){
	action->send(REQUEST_BELT_SPEED, BeltSpeedMessage(g_itemHandoverFsmId, BeltSpeedMessage::STOP));
}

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
	action->send(REQUEST_BELT_SPEED, BeltSpeedMessage(g_itemHandoverFsmId, BeltSpeedMessage::FAST));
	new(this) PublishSpeedItemHandoverFestoOne;
	enterByDefaultEntryPoint();
}
