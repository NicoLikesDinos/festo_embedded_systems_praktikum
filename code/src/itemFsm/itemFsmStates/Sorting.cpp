/*
 *  Sorting.cpp
 *
 *  Created on: 08.12.2024
 *      Author: LH
 */

#include "Sorting.h"

void Sorting::entry() {
    action->send(Event::SORTING_REQUEST);
}

void Sorting::sortingAnswer(uint32_t val) {
    action->unregisterFromMD();
    if(val == 1) {
        action->registerAtLB3();
        leavingState();
        new(this) MovingToLightBarrier3;
        enterByDefaultEntryPoint();
    } else {
        resgisterAtLB4();
        leavingState();
        new(this) ExitingToSlide;
        enterByDefaultEntryPoint();
    }
}