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
    action->setPotentialDistanceTimer();
}
void MovingToJunction::exit() {
    action->deletePotentialDistanceTimer();
}

void MovingToJunction::lightBarrier2(uint32_t val) {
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
void MovingToJunction::metal(uint32_t val) {
    if(val == 1) {
        if(action->validateDistance()) {
            action->enterMetalValue();
            leavingState();
            new(this) MetalDetected;
            enterByDefaultEntryPoint();
        } else {
            action->send(ERROR_UNEXPECTED_EVENT);
        }
    }
}
void MovingToJunction::timerEvent(uint32_t val) {
    if(action->checkPotentialDistance()) {
        leavingState();
        new(this) MovingToHS;
        enterByDefaultEntryPoint();
    } else {
        action->unregisterFromAll();
        action->send(ERROR_ITEM_LOST);
        action->send(LEAVING_MSG);
        leavingState();
        new(this) PseudoEndStateItem;
    }
}
