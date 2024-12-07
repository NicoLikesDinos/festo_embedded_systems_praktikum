/*
 *  InitItem.cpp
 *
 *  Created on: 06.12.2024
 *      Author: LH
 */

#include "InLightBarrier1.h"

void InLightBarrier1::entry() {
    action->initItem();
    action->moveFast();
}

void InLightBarrier1::lightBarrier1(uint32_t val) {
    if(val == 0) {
        leavingState();
        action->unregisterAtLB1();
        action->registerAtHS();
        action->send(Event::NEW_ITEM);
    
        new(this) MovingToHS;
        enterByDefaultEntryPoint();
    }
}
void InLightBarrier1::timerEvent(uint32_t val) {//TODO: Implement timerEvent trigger for 
    
}