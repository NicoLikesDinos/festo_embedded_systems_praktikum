/*
 *  MetalDetected.cpp
 *
 *  Created on: 08.12.2024
 *      Author: LH
 */

#include "MetalDetected.h"

void MetalDetected::entry() {
    action->setPotentialDistanceTimer();
}
void MetalDetected::exit() {
    action->deletePotentialDistanceTimer();
}

void MetalDetected::lightBarrier2(uint32_t val) {
    if(val == 1) {
        if(action->validateDistance() == "OK") {
            leavingState();
            new(this) Sorting;
            enterByDefaultEntryPoint();
        } else {
            action->send(Event::ERROR_UNEXPECTED_EVENT);
        }
    }
}

void MetalDetected::timerEvent(uint32_t val) {
    if (action->checkPotentialDistance() == "OK") {
        leavingState();
        new(this) MovingToJunction;
        enterByDefaultEntryPoint();
    } else {
        action->unregisterFromAll();
        action->send(Event::ERROR_ITEM_LOST);
        action->send(Event::LEAVING_MSG);
        leavingState();
        new(this) PseudoEndStateItem;
    }
}