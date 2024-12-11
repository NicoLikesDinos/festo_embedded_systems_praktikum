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
    action->setPotentialDistanceTimer();
}
void MetalDetected::exit() {
    action->deletePotentialDistanceTimer();
}

void MetalDetected::lightBarrier2(uint32_t val) {
    if(val == 1) {
        if(action->validateDistance()) {
            leavingState();
            new(this) Sorting;
            enterByDefaultEntryPoint();
        } else {
            action->send(ERROR_UNEXPECTED_EVENT);
        }
    }
}

void MetalDetected::timerEvent(uint32_t val) {
    if (action->checkPotentialDistance()) {
        leavingState();
        new(this) MovingToJunction;
        enterByDefaultEntryPoint();
    } else {
        action->unregisterFromAll();
        action->send(ERROR_ITEM_LOST);
        action->send(LEAVING_MSG);
        leavingState();
        new(this) PseudoEndStateItem;
    }
}
