/*
 *  ExitingToSlide.cpp
 *
 *  Created on: 08.12.2024
 *      Author: LH
 */

#include "ExitingToSlide.h"
#include "PseudoEndStateItem.h"

void ExitingToSlide::entry() {
    action->setPotentialDistanceTimer(data, g_calibrationValues.maxDistAtHs);
}
void ExitingToSlide::exit() {
    action->deletePotentialDistanceTimer();
}

void ExitingToSlide::lightBarrier4(uint32_t val) {
    if(val == 1) {
        action->unregisterAtLB4();
        action->unregisterAtMotor(data->m_itemId);
        ItemPayload payload;
        payload.height = data->m_height;
        payload.itemId = data->m_itemId;
        payload.itemType = data->m_itemType;
        action->send(LEAVING_MSG, payload);
        action->send(END_SLIDE_MSG, payload);
        leavingState();
        new(this) PseudoEndStateItem;
        enterByDefaultEntryPoint();
    }
}

void ExitingToSlide::timerEvent(uint32_t val) {
    if(action->checkPotentialDistance(data, g_calibrationValues.maxDistAtLb4) == false) { //TODO: PotentialDistance not implemented yet
        action->unregisterFromAll();
        ItemPayload itemPayload;
        itemPayload.height = data->m_height;
        itemPayload.itemId = data->m_itemId;
        itemPayload.itemType = data->m_itemType;
        ErrorPayload errorPayload;
        errorPayload.itemID = data->m_itemId;
        errorPayload.position = ErrorPayload::LB4;
        action->send(ERROR_ITEM_LOST, errorPayload);
        action->send(LEAVING_MSG, itemPayload);
        leavingState();
        new(this) PseudoEndStateItem;//TODO: Question: is this needed?
        enterByDefaultEntryPoint();
    } else if (action->checkPotentialDistance(data, g_calibrationValues.maxDistAtLb4)) {
            leavingState();
            new(this) ExitingToSlide;
            enterByDefaultEntryPoint();
    }
}
