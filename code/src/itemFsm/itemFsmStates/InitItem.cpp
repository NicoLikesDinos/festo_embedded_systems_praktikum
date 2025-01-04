/*
 *  InitItem.cpp
 *
 *  Created on: 06.12.2024
 *      Author: LH
 */

#include "InitItem.h"
#include "InLightBarrier1.h"


void InitItem::entry(){
    action->registerAtLB1();
}

void InitItem::lightBarrier1(uint32_t val){
    if(val == 1){
        if(action->validateDistance(data, g_calibrationValues.minDistAtLb1)){//TODO: not implemented yet
            leavingState();
            action->setBeltCountInSensor(data);
            action->initItem(data);
            action->moveFast(data->m_itemId);
            new(this) InLightBarrier1;
            enterByDefaultEntryPoint();
        }else{
        	ErrorPayload payload;
        	payload.itemID = data->m_itemId;
        	payload.position = ErrorPayload::LB1;
            action->send(ERROR_UNEXPECTED_EVENT, payload);
        }
    }
    LOG("[InitItem]::lightBarrier1 got Event val: " << val)
}

void InitItem::initItemMsg(uint32_t val){
	data->m_itemId = ((ItemPayload*)&val)->itemId;
	data->m_itemTypeFestoOne = ((ItemPayload*)&val)->itemType;
    data->m_height = ((ItemPayload*)&val)->height;
}


