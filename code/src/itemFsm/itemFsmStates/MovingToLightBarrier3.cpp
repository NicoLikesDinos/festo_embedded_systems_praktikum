/*
 *  MovingToLightBarrier3.cpp
 *
 *  Created on: 08.12.2024
 *      Author: LH
 */

#include "MovingToLightBarrier3.h"
#include "InLightBarrier3.h"

void MovingToLightBarrier3::entry() {
    action->setPotentialDistanceTimer(data, g_calibrationValues.minDistAtLb3);
}
void MovingToLightBarrier3::exit() {
    action->deletePotentialDistanceTimer();
}

void MovingToLightBarrier3::lightBarrier3(uint32_t val) {
    if(val == 1) {
        if(action->validateDistance(data, g_calibrationValues.minDistAtLb3)) {
            leavingState();
            new(this) InLightBarrier3;
            enterByDefaultEntryPoint();
        } else {
            action->send(ERROR_UNEXPECTED_EVENT);
        }
    }
}

void MovingToLightBarrier3::timerEvent(uint32_t val) {
    if(action->checkPotentialDistance(data, g_calibrationValues.maxDistAtLb3) == false) { //TODO: PotentialDistance not implemented yet
        action->unregisterFromAll();
        ItemPayload payload;
        payload.height = data->m_height;
        payload.itemId = data->m_itemId;
        payload.itemType = data->m_itemType;
        action->send(ERROR_ITEM_LOST, payload);
        action->send(LEAVING_MSG, payload);
        leavingState();
        new(this) InLightBarrier3;//TODO: Question: is this needed?
    } else if (action->checkPotentialDistance(data, g_calibrationValues.maxDistAtLb3)) {
            leavingState();
            new(this) MovingToLightBarrier3;
            enterByDefaultEntryPoint();
    }
}
