/*
 *  InLightBarrier3.cpp
 *
 *  Created on: 06.12.2024
 *      Author: LH
 */

#include "InLightBarrier3.h"
#include "PseudoEndStateItem.h"

void InLightBarrier3::entry() {
    action->setInSensorTimer(data);
}

void InLightBarrier3::exit() {
    action->deleteInSensorTimer();
}

void InLightBarrier3::lightBarrier3(uint32_t val) {
    if(val == 0) {
        ItemPayload payload =  ItemPayload(data->m_itemId, data->m_itemType, data->m_height);
        action->send(LEAVING_MSG, payload);
        action->unregisterAtMotor(data->m_itemId);
        leavingState();
        action->unregisterFromAll(data->m_itemId);
        new(this) PseudoEndStateItem;
        enterByDefaultEntryPoint();
    }
}

void InLightBarrier3::inSensorTimer(uint32_t val) {
	if(action->checkInSensorDistance(data)){
		leavingState();
		new(this) InLightBarrier3;
		enterByDefaultEntryPoint();
	} else{
		LOG("[SensingHeight] inSensorTimer distance NOK")

		action->send(NEW_ITEM, 0);
		LOG("[SensingHeight]::inSensorTimer NEW_ITEM sent")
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
