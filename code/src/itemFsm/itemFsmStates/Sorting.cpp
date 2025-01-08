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
	LOG("[Sorting] entry")
    ItemPayload itemPayload =  ItemPayload(data->m_itemId, data->m_itemType, data->m_height);
    action->send(SORTING_REQUEST, itemPayload);
}

void Sorting::sortingAnswer(uint32_t val) {
	LOG("[Sorting] sortingAnswer val: " << val )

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
