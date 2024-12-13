/*
 *  ExitingToSlide.cpp
 *
 *  Created on: 08.12.2024
 *      Author: LH
 */

#include "ExitingToSlide.h"
#include "PseudoEndStateItem.h"

void ExitingToSlide::entry() {
    action->setPotentialDistanceTimer(data, g_calibrationValues.minDistAtHs);
}
void ExitingToSlide::exit() {
    action->deletePotentialDistanceTimer();
}

void ExitingToSlide::lightBarrier4(uint32_t val) {
    if(val == 1) {
        action->unregisterAtLB4();
        action->unregisterAtMotor(data->m_itemId);
        action->send(LEAVING_MSG);
        action->send(END_SLIDE_MSG);
        leavingState();
        new(this) PseudoEndStateItem;
        enterByDefaultEntryPoint();
    }
}

void ExitingToSlide::timerEvent(uint32_t val) {
    if(action->checkPotentialDistance(data, g_calibrationValues.maxDistanceAtLb4) == false) { //TODO: PotentialDistance not implemented yet
        action->unregisterFromAll();
        action->send(ERROR_ITEM_LOST);
        action->send(LEAVING_MSG);
        leavingState();
        new(this) PseudoEndStateItem;//TODO: Question: is this needed?
        enterByDefaultEntryPoint();
    } else if (action->checkPotentialDistance(data, g_calibrationValues.maxDistanceAtLb4)) {
            leavingState();
            new(this) ExitingToSlide;
            enterByDefaultEntryPoint();
    }
}
