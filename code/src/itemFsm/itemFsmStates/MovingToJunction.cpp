/*
 *  MovingToJunction.cpp
 *
 *  Created on: 06.12.2024
 *      Author: LH
 */

#include "MovingToJunction.h"
#include "Sorting.h"
#include "MetalDetected.h"
#include "MovingToHS.h"
#include "PseudoEndStateItem.h"


void MovingToJunction::entry() {
	action->evalType(data);
    action->setPotentialDistanceTimer(data, g_calibrationValues.maxDistAtLb2);
    LOG("MovingToJunction::entry")
}
void MovingToJunction::exit() {
    action->deletePotentialDistanceTimer();
    LOG("MovingToJunction::exit")
}

void MovingToJunction::lightBarrier2(uint32_t val) {
	LOG("[MovingToJunction] lightBarrier2 val: " << val)
    if(val == 1) {
        if(action->validateDistance(data, g_calibrationValues.minDistAtLb2)) {
            leavingState();
            //action->evalType(data);
            new(this) Sorting;
            enterByDefaultEntryPoint();
        } else {
        	LOG("[ItemFSM][MovingToJunction] LB2 Invalid Distance (too early")
        	ErrorPayload payload;
        	payload.itemID = g_invalidItemId;
        	payload.position = ErrorPayload::LB2;
    		action->send(ERROR_UNEXPECTED_EVENT, payload);
            leavingState();
            new(this) MovingToJunction;
            enterByDefaultEntryPoint();

        }
    
    }
}
void MovingToJunction::metal(uint32_t val) {
    if(val == 1) {
        if(action->validateDistance(data, g_calibrationValues.minDistAtMetal)) {
            action->enterMetalValue(data);
            action->setBeltCountInSensor(data);
            leavingState();
            new(this) MetalDetected;
            enterByDefaultEntryPoint();
        } else {
        	LOG("[ItemFSM][MovingToJunction] metal Invalid Distance")
        	ErrorPayload payload;
        	payload.itemID = g_invalidItemId;
        	payload.position = ErrorPayload::UNKNOWN;
            action->send(ERROR_UNEXPECTED_EVENT, payload);
        }
    }
}
void MovingToJunction::timerEvent(uint32_t val) {
    if(action->checkPotentialDistance(data, g_calibrationValues.maxDistAtLb2) == false) {
    	LOG("Current BeltCount: " << data->m_motorContext->getBeltCount()-data->m_startBeltCount)
    	LOG("maxDistAtLb2: " << g_calibrationValues.maxDistAtLb2)
        action->unregisterFromAll(data->m_itemId);
        ItemPayload payload =  ItemPayload(data->m_itemId, data->m_itemType, data->m_height);
        ErrorPayload errorPayload;
        errorPayload.itemID = data->m_itemId;
        errorPayload.position = ErrorPayload::UNKNOWN;
        action->send(ERROR_ITEM_LOST, errorPayload);
        action->send(LEAVING_MSG, payload);
        leavingState();
        new(this) PseudoEndStateItem;//TODO: Question: is this needed?
        enterByDefaultEntryPoint();
    } else if(action->checkPotentialDistance(data, g_calibrationValues.maxDistAtLb2)) {
        leavingState();
        new(this) MovingToJunction;
        enterByDefaultEntryPoint();
    }
}
