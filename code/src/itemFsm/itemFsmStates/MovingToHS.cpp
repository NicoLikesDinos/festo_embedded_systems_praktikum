/*
 *  MovingToHS.cpp
 *
 *  Created on: 07.12.2024
 *      Author: LH
 */

#include "MovingToHS.h"
#include "SensingHeight.h"
#include "PseudoEndStateItem.h"

#define BELT_HEIGHT 6500

void MovingToHS::entry() {
    action->setPotentialDistanceTimer();
}
void MovingToHS::exit() {
    action->deletePotentialDistanceTimer();
}
void MovingToHS::heightSensorSample(uint32_t val) {
    if(val != BELT_HEIGHT) { // TODO: BeltHeight not implemented yet
        if(action->validateDistance()) { //TODO: validateDistance not implemented yet
            action->moveSlow(data->m_itemId);
            leavingState();
            data->m_heightSensorSamples.push_back(val);//first height sensor sample
            new(this) SensingHeight;
            enterByDefaultEntryPoint();
        } else {
            action->send(ERROR_UNEXPECTED_EVENT);
        }
    }
}
void MovingToHS::timerEvent(uint32_t val) {
    if(action->checkPotentialDistance() == false) { //TODO: PotentialDistance not implemented yet
        action->unregisterFromAll();
        action->send(ERROR_ITEM_LOST);
        action->send(LEAVING_MSG);
        leavingState();
        new(this) PseudoEndStateItem;//TODO: Question: is this needed?
    } else if (action->checkPotentialDistance()) {
            leavingState();
            new(this) SensingHeight;
            enterByDefaultEntryPoint();
    }
}
