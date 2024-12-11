/*
 *  ExitingToSlide.cpp
 *
 *  Created on: 08.12.2024
 *      Author: LH
 */

#include "ExitingToSlide.h"
#include "PseudoEndStateItem.h"

void ExitingToSlide::entry() {
    action->setPotentialDistanceTimer();
}
void ExitingToSlide::exit() {
    action->deletePotentialDistanceTimer();
}

void ExitingToSlide::lightBarrier4(uint32_t val) {
    if(val == 1) {
        action->unregisterAtLB4();
        action->send(LEAVING_MSG);
        action->send(END_SLIDE_MSG);
        leavingState();
        new(this) PseudoEndStateItem;
        enterByDefaultEntryPoint();
    }
}

void ExitingToSlide::timerEvent(uint32_t val) {

}
