/*
 *  InLightBarrier3.cpp
 *
 *  Created on: 06.12.2024
 *      Author: LH
 */

#include "InLightBarrier3.h"
#include "PseudoEndStateItem.h"

void InLightBarrier3::entry() {
    ItemPayload payload;
    payload.height = data->m_height;
    payload.itemId = data->m_itemId;
    payload.itemType = data->m_itemType;
    action->send(END_BELT_MSG, payload);
}
void InLightBarrier3::exit() {
    action->unregisterAtMotor(data->m_itemId);
}
void InLightBarrier3::lightBarrier3(uint32_t val) {
    if(val == 0) {
        ItemPayload payload;
        payload.height = data->m_height;
        payload.itemId = data->m_itemId;
        payload.itemType = data->m_itemType;
        action->send(LEAVING_MSG, payload);
        leavingState();
        new(this) PseudoEndStateItem;
        enterByDefaultEntryPoint();
    }
}
void InLightBarrier3::timerEvent(uint32_t val) {
	if(action->checkPotentialDistance(data, (g_calibrationValues.maxDistAtLb3 + g_calibrationValues.itemLength))){


	}
}
