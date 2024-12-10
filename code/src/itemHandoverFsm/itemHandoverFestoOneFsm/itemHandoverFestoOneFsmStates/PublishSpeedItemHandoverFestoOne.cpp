/*
 *  PublishSpeedItemHandoverFestoOne.cpp
 *
 *  Created on: 09.12.2024
 *  Author: Paul
 */

#include "PublishSpeedItemHandoverFestoOne.h"
#include "IdleItemHandoverFestoOne.h"
#include "WaitingForAnswerItemHandoverFestoOne.h"

// TODO:
// do / send(EXT_MTR_SPD_CHANGE)

void PublishSpeedItemHandoverFestoOne::estopClear(uint32_t val){
	leavingState();
	new(this) IdleItemHandoverFestoOne;
	enterByDefaultEntryPoint();
}

void PublishSpeedItemHandoverFestoOne::resetMachine(uint32_t val){
	leavingState();
	new(this) IdleItemHandoverFestoOne;
	enterByDefaultEntryPoint();
}

void PublishSpeedItemHandoverFestoOne::extItemRc(uint32_t val){
	leavingState();
    action->send(REQUEST_BELT_SPEED, MotorContext::BeltSpeed::UNREGISTER);
	new(this) IdleItemHandoverFestoOne;
	enterByDefaultEntryPoint();
}

void PublishSpeedItemHandoverFestoOne::extSyncBeltCont(uint32_t val){
	leavingState();
	new(this) PublishSpeedItemHandoverFestoOne;
	enterByDefaultEntryPoint();
}

void PublishSpeedItemHandoverFestoOne::extSyncBeltStop(uint32_t val){
	leavingState();
	new(this) WaitingForAnswerItemHandoverFestoOne;
	enterByDefaultEntryPoint();
}

void PublishSpeedItemHandoverFestoOne::extTransferLost(uint32_t val){
	leavingState();
    action->send(ERROR_ITEM_LOST);
    action->send(REQUEST_BELT_SPEED, MotorContext::BeltSpeed::UNREGISTER);
	new(this) IdleItemHandoverFestoOne;
	enterByDefaultEntryPoint();
}
