/*
 *  InLightBarrier3.cpp
 *
 *  Created on: 06.12.2024
 *      Author: LH
 */

#include "InLightBarrier3.h"
#include "PseudoEndStateItem.h"

void InLightBarrier3::entry() {
    action->send(END_BELT_MSG);
}
void InLightBarrier3::exit() {
    action->unregisterAtMotor(data->m_itemId);
}
void InLightBarrier3::lightBarrier3(uint32_t val) {
    if(val == 0) {
        action->send(LEAVING_MSG);
        leavingState();
        new(this) PseudoEndStateItem;
        enterByDefaultEntryPoint();
    }
}
void InLightBarrier3::timerEvent(uint32_t val) {

}
