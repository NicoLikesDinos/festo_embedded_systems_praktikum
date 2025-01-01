/*
 *  Sorting.cpp
 *
 *  Created on: 08.12.2024
 *      Author: LH
 */

#include "Sorting.h"
#include "MovingToLightBarrier3.h"
#include "ExitingToSlide.h"

void Sorting::entry() {

	//TODO welches value?
    action->send(SORTING_REQUEST);
}

void Sorting::sortingAnswer(uint32_t val) {
    action->unregisterAtMD();
    if(val == 1) {
        action->registerAtLB3();
        leavingState();
        new(this) MovingToLightBarrier3;
        enterByDefaultEntryPoint();
    } else {
        action->registerAtLB4();
        leavingState();
        new(this) ExitingToSlide;
        enterByDefaultEntryPoint();
    }
}
void Sorting::timerEvent(uint32_t val){
}
