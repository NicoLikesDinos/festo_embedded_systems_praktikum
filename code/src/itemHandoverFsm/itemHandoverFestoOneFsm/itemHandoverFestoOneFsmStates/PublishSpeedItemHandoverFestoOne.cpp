/*
 *  PublishSpeedItemHandoverFestoOne.cpp
 *
 *  Created on: 09.12.2024
 *  Author: Paul
 */

#include "PublishSpeedItemHandoverFestoOne.h"
#include "IdleItemHandoverFestoOne.h"
#include "WaitingForFesto2ItemHandoverFestoOne.h"
#include "../../../global.h"

void PublishSpeedItemHandoverFestoOne::motorSpeedChange(uint32_t val){
	leavingState();
	action->send(EXT_MTR_SPD_CHANGE, val);
	new(this) PublishSpeedItemHandoverFestoOne;
	enterByDefaultEntryPoint();
}

void PublishSpeedItemHandoverFestoOne::estopClear(uint32_t val){
	leavingState();
	action->send(REQUEST_BELT_SPEED, BeltSpeedMessage(g_itemHandoverFsmId, BeltSpeedMessage::UNREGISTER));
	new(this) IdleItemHandoverFestoOne;
	enterByDefaultEntryPoint();
}

void PublishSpeedItemHandoverFestoOne::resetMachine(uint32_t val){
	leavingState();
	action->send(REQUEST_BELT_SPEED, BeltSpeedMessage(g_itemHandoverFsmId, BeltSpeedMessage::UNREGISTER));
	new(this) IdleItemHandoverFestoOne;
	enterByDefaultEntryPoint();
}

void PublishSpeedItemHandoverFestoOne::extItemRc(uint32_t val){
	leavingState();
    action->send(REQUEST_BELT_SPEED, BeltSpeedMessage(g_itemHandoverFsmId, BeltSpeedMessage::UNREGISTER));
	new(this) IdleItemHandoverFestoOne;
	enterByDefaultEntryPoint();
}

void PublishSpeedItemHandoverFestoOne::extSyncBeltStop(uint32_t val){
	leavingState();
	new(this) WaitingForFesto2ItemHandoverFestoOne;
	enterByDefaultEntryPoint();
}

void PublishSpeedItemHandoverFestoOne::extTransferLost(uint32_t val){
	leavingState();
	ErrorPayload itemLostPayload(val);
    action->send(ERROR_ITEM_LOST, itemLostPayload);
    action->send(REQUEST_BELT_SPEED, BeltSpeedMessage(g_itemHandoverFsmId, BeltSpeedMessage::UNREGISTER));
	new(this) IdleItemHandoverFestoOne;
	enterByDefaultEntryPoint();
}
