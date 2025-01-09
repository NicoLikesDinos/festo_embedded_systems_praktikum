/*
 *  MetalDetected.cpp
 *
 *  Created on: 08.12.2024
 *      Author: LH
 */

#include "MetalDetected.h"
#include "Sorting.h"
#include "PseudoEndStateItem.h"
#include "MovingToJunction.h"

void MetalDetected::entry() {
    action->setPotentialDistanceTimer(data, g_calibrationValues.minDistAtLb2);
}
void MetalDetected::exit() {
    action->deletePotentialDistanceTimer();
}

void MetalDetected::lightBarrier2(uint32_t val) {
    if(val == 1) {
        if(action->validateDistance(data, g_calibrationValues.minDistAtLb2)) {
            leavingState();
            new(this) Sorting;
            enterByDefaultEntryPoint();
        } else {
        	LOG("[ItemFSM][MetalDetected] Invalid Distance")
        	ErrorPayload payload;
        	payload.itemID = g_invalidItemId;
        	payload.position = ErrorPayload::UNKNOWN;
            action->send(ERROR_UNEXPECTED_EVENT, payload);
            leavingState();
            new(this) MetalDetected;
            enterByDefaultEntryPoint();
        }
    }
}

void MetalDetected::timerEvent(uint32_t val) {
    if(action->checkPotentialDistance(data, g_calibrationValues.maxDistAtLb2) == false) { //TODO: PotentialDistance not implemented yet
        action->unregisterFromAll(data->m_itemId);
    	ErrorPayload payload;
    	payload.itemID = g_invalidItemId;
    	payload.position = ErrorPayload::UNKNOWN;
        action->send(ERROR_ITEM_LOST);
        action->send(LEAVING_MSG);
        leavingState();
        new(this) PseudoEndStateItem;//TODO: Question: is this needed?
        enterByDefaultEntryPoint();
    } else if (action->checkPotentialDistance(data, g_calibrationValues.maxDistAtLb2)) {
            leavingState();
            new(this) MetalDetected;
            enterByDefaultEntryPoint();
    }

}
