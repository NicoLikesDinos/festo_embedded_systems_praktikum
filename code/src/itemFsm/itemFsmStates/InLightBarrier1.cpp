/*
 *  InitItem.cpp
 *
 *  Created on: 06.12.2024
 *      Author: LH
 */

#include "InLightBarrier1.h"
#include "MovingToHS.h"


void InLightBarrier1::entry() {
    action->initItem(data);
    action->moveFast(data->m_itemId);
}

void InLightBarrier1::lightBarrier1(uint32_t val) {
    if(val == 0) {
        leavingState();
        action->unregisterAtLB1();
        action->registerAtHS();
        action->send(NEW_ITEM);
    
        new(this) MovingToHS;
        enterByDefaultEntryPoint();
    }
}
void InLightBarrier1::initItemMsg(uint32_t val){
	data->m_itemId = (val & 0xFFFF0000) >> 16;
	data->m_itemType = (ItemPayload::ItemType) ((val & 0x0000FF00) >> 8);
    data->m_height = (val & 0x000000FF);
}
void InLightBarrier1::timerEvent(uint32_t val) {//TODO: Implement timerEvent trigger for 
    
}
