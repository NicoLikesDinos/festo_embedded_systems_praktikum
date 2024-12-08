/*
 *  MovingToJunction.cpp
 *
 *  Created on: 06.12.2024
 *      Author: LH
 */

#include "MovingToJunction.h"

void MovingToJunction::entry() {
    action->setPotentialDistanceTimer();
}
void MovingToJunction::exit() {
    action->deletePotentialDistanceTimer();
}

void MovingToJunction::lightBarrier2(uint32_t val) {
    if(val == 1) {
        if(action->validateDistance() == "ok") {
            leavingState();
            new(this) Sorting;
            enterByDefaultEntryPoint();
        } else {
            action->send(Event::ERROR_UNEXPECTED_EVENT);
        }
    
    }
}
void MovingToJunction::metal(uint32_t val) {
    if(val == 1) {
        if(action->validateDistance() == "ok") {
            action->enterMetalValue();
            leavingState();
            new(this) MetalDetected;
            enterByDefaultEntryPoint();
        } else {
            action->send(Event::ERROR_UNEXPECTED_EVENT);
        }
    }
}
void MovingToJunction::timerEvent(uint32_t val) {
    if(action->checkPotentialDistance() == "OK") {
        leavingState();
        new(this) MovingToHS;
        enterByDefaultEntryPoint();
    } else {
        action->unregisterFromAll();
        action->send(Event::ERROR_ITEM_LOST);
        action->send(Event::LEAVING_MSG);
        leavingState();
        new(this) PseudoEndStateItem;
    }

