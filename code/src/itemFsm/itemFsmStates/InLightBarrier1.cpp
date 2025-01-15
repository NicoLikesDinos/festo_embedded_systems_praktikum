/*
 *  InitItem.cpp
 *
 *  Created on: 06.12.2024
 *      Author: LH
 */

#include "InLightBarrier1.h"
#include "MovingToHS.h"
#include "PseudoEndStateItem.h"


void InLightBarrier1::entry() {
    action->setInSensorTimer(data);
    //LOG("[InLightBarrier1] entry")
}
void InLightBarrier1::exit(){
	action->deleteInSensorTimer();
    //LOG("[InLightBarrier1] exit")
}
void InLightBarrier1::lightBarrier1(uint32_t val) {
    if(val == 0) {
        action->initItem(data);
        action->unregisterAtLB1();
        action->registerAtHS();
        action->send(NEW_ITEM);
        leavingState();
        new(this) MovingToHS;
        enterByDefaultEntryPoint();
    }
}
void InLightBarrier1::initItemMsg(uint32_t val){
	data->m_itemId = ((ItemPayload*)&val)->itemId;
	data->m_itemTypeFestoOne = ((ItemPayload*)&val)->itemType;
    data->m_height = ((ItemPayload*)&val)->height;
}
void InLightBarrier1::inSensorTimer(uint32_t val) {
    //LOG("[InLightBarrier1] inSensorTimer")
    if(action->checkInSensorDistance(data)){

		leavingState();
		new(this) InLightBarrier1;
		enterByDefaultEntryPoint();
    } else {
        LOG("[InLightBarrier1] inSensorTimer distance NOK")
        
		action->send(NEW_ITEM, 0);
        LOG("[InLightBarrier1]::inSensorTimer NEW_ITEM sent")
    	ErrorPayload payload;
		payload.itemID = data->m_itemId;
		payload.position = ErrorPayload::LB1;
		action->send(ERROR_ITEM_LOST, payload);
		ItemPayload itemPayload =  ItemPayload(data->m_itemId, data->m_itemType, data->m_height);
		action->send(LEAVING_MSG, itemPayload);

		leavingState();
		new(this) PseudoEndStateItem;
		enterByDefaultEntryPoint();

    }
}
