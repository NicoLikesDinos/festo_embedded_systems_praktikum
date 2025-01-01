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
    action->setPotentialDistanceTimer(data, g_calibrationValues.minDistAtLb2);
}
void MovingToJunction::exit() {
    action->deletePotentialDistanceTimer();
}

void MovingToJunction::lightBarrier2(uint32_t val) {
    if(val == 1) {
        if(action->validateDistance(data, g_calibrationValues.minDistAtLb2)) {
            leavingState();
            new(this) Sorting;
            enterByDefaultEntryPoint();
        } else {
            action->send(ERROR_UNEXPECTED_EVENT, ErrorPayload::LB2);
            leavingState();
            new(this) MovingToHS;
            enterByDefaultEntryPoint();
        }
    
    }
}
void MovingToJunction::metal(uint32_t val) {
    if(val == 1) {
        if(action->validateDistance(data, g_calibrationValues.minDistAtMetal)) {
            action->enterMetalValue(data);
            leavingState();
            new(this) MetalDetected;
            enterByDefaultEntryPoint();
        } else {
            action->send(ERROR_UNEXPECTED_EVENT);
        }
    }
}
void MovingToJunction::timerEvent(uint32_t val) {
    if(action->checkPotentialDistance(data, g_calibrationValues.maxDistAtLb2) == false) {
        action->unregisterFromAll();
        ItemPayload payload;
        payload.height = data->m_height;
        payload.itemId = data->m_itemId;
        payload.itemType = data->m_itemType;
        action->send(ERROR_ITEM_LOST, payload);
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
