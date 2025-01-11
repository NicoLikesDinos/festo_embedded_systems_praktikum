/*
 *  InitItem.cpp
 *
 *  Created on: 06.12.2024
 *      Author: LH
 */

#include "InitItem.h"
#include "InLightBarrier1.h"


void InitItem::entry(){
    LOG("[InitItem]::entry")
	if(g_isFesto1){
    action->registerAtLB1();
	}
}

void InitItem::lightBarrier1(uint32_t val){
    if(val == 1){
            leavingState();
            action->setBeltCountInSensor(data);
            action->moveFast(data->m_itemId);
            new(this) InLightBarrier1;
            enterByDefaultEntryPoint();
	}else{
	/*	ErrorPayload payload;
		payload.itemID = g_invalidItemId;
		payload.position = ErrorPayload::LB1;
		action->send(ERROR_UNEXPECTED_EVENT, payload);
		*/
	}
    LOG("[InitItem]::lightBarrier1 got Event val: " << val)
}

void InitItem::initItemMsg(uint32_t val){
	action->registerAtLB1();
	data->m_itemId = ((ItemPayload*)&val)->itemId;
	data->m_itemTypeFestoOne = ((ItemPayload*)&val)->itemType;
    data->m_height = ((ItemPayload*)&val)->height;
}


