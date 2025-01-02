/*
 *  WaitingForFesto2ItemHandoverFestoOne.cpp
 *
 *  Created on: 09.12.2024
 *  Author: Paul
 */

#include "WaitingForAnswerItemHandoverFestoOne.h"
#include "IdleItemHandoverFestoOne.h"
#include "PublishSpeedItemHandoverFestoOne.h"
#include "WaitingForFesto2ItemHandoverFestoOne.h"
#include "../../../global.h"

void WaitingForFesto2ItemHandoverFestoOne::entry(){
	action->send(REQUEST_BELT_SPEED, BeltSpeedMessage(g_itemHandoverFsmId, BeltSpeedMessage::STOP));
}

void WaitingForFesto2ItemHandoverFestoOne::estopClear(uint32_t val){
	leavingState();
	action->send(REQUEST_BELT_SPEED, BeltSpeedMessage(g_itemHandoverFsmId, BeltSpeedMessage::UNREGISTER));
	new(this) IdleItemHandoverFestoOne;
	enterByDefaultEntryPoint();
}

void WaitingForFesto2ItemHandoverFestoOne::resetMachine(uint32_t val){
	leavingState();
	action->send(REQUEST_BELT_SPEED, BeltSpeedMessage(g_itemHandoverFsmId, BeltSpeedMessage::UNREGISTER));
	new(this) IdleItemHandoverFestoOne;
	enterByDefaultEntryPoint();
}

void WaitingForFesto2ItemHandoverFestoOne::extSyncBeltCont(uint32_t val){
	leavingState();
	action->send(REQUEST_BELT_SPEED, BeltSpeedMessage(g_itemHandoverFsmId, BeltSpeedMessage::FAST));
	new(this) PublishSpeedItemHandoverFestoOne;
	enterByDefaultEntryPoint();
}
