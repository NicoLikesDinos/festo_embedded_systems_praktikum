/*
 *  InLightBarrier3.cpp
 *
 *  Created on: 06.12.2024
 *      Author: LH
 */

#include "InLightBarrier3.h"

void InLightBarrier3::entry() {
    action->send(Event::END_BELT_MSG);
}
void InLightBarrier3::exit() {
    action->unregisterAtMotor();
}
void InLightBarrier3::lightBarrier3(uint32_t val) {
    if(val == 0) {
        action->send(Event::LEAVING_MSG);
        leavingState();
        new(this) PseudoEndStateItem;
        enterByDefaultEntryPoint();
    }
}