/*
 *  MovingToLightBarrier3.cpp
 *
 *  Created on: 08.12.2024
 *      Author: LH
 */

#include "MovingToLightBarrier3.h"

void MovingToLightBarrier3::entry() {
    action->setPotentialDistanceTimer();
}
void MovingToLightBarrier3::exit() {
    action->deletePotentialDistanceTimer();
}

void MovingToLightBarrier3::lightBarrier3(uint32_t val) {
    if(val == 1) {
        if(action->validateDistance() == "OK") {
            leavingState();
            new(this) InLightBarrier3;
            enterByDefaultEntryPoint();
        } else {
            action->send(Event::ERROR_UNEXPECTED_EVENT);
        }
    }
}