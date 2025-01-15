/*
 *  MovingToLightBarrier3.cpp
 *
 *  Created on: 08.12.2024
 *      Author: LH
 */

#include "MovingToLightBarrier3.h"
#include "InLightBarrier3.h"
#include "PseudoEndStateItem.h"

void MovingToLightBarrier3::entry() {
    action->setPotentialDistanceTimer(data, g_calibrationValues.minDistAtLb3);

}
void MovingToLightBarrier3::exit() {
    action->deletePotentialDistanceTimer();
}

void MovingToLightBarrier3::lightBarrier3(uint32_t val) {
    if(val == 1) {
        if(action->validateDistance(data, g_calibrationValues.minDistAtLb3)) {
         
            ItemPayload payload =  ItemPayload(data->m_itemId, data->m_itemType, data->m_height);
            action->send(END_BELT_MSG, payload);
            action->setBeltCountInSensor(data);
            action->unregisterAtMotor(data->m_itemId);  
            
            leavingState();
            new(this) InLightBarrier3;
            enterByDefaultEntryPoint();
        } else {
        	LOG("[MovingToLightBarrier3]::lightBarrier3 validateDistance NOK")
        	ErrorPayload payload;
        	payload.itemID = g_invalidItemId;
        	payload.position = ErrorPayload::LB3;
            action->send(ERROR_UNEXPECTED_EVENT, payload);
        }
    }
}

void MovingToLightBarrier3::lightBarrier2(uint32_t val){
	if(val == 0){
		action->unregisterAtMD();
	}
}

void MovingToLightBarrier3::timerEvent(uint32_t val) {
//	LOG("[ MovingToLightBarrier]")
    if(action->checkPotentialDistance(data, g_calibrationValues.maxDistAtLb3) == false) {
    	LOG("[ MovingToLightBarrier]::timerEvent checkPotentialDistance NOK ")

        action->unregisterFromAll(data->m_itemId);
        ItemPayload payload =  ItemPayload(data->m_itemId, data->m_itemType, data->m_height);
        ErrorPayload errorPayload;
     	errorPayload.itemID = data->m_itemId;
        errorPayload.position = ErrorPayload::UNKNOWN;
        action->send(ERROR_ITEM_LOST, errorPayload);
        action->send(LEAVING_MSG, payload);

        leavingState();
        new(this) PseudoEndStateItem;
        enterByDefaultEntryPoint();

    } else if (action->checkPotentialDistance(data, g_calibrationValues.maxDistAtLb3)) {
            leavingState();
            new(this) MovingToLightBarrier3;
            enterByDefaultEntryPoint();
    }
}
