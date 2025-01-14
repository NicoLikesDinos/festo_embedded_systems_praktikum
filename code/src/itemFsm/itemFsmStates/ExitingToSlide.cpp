/*
 *  ExitingToSlide.cpp
 *
 *  Created on: 08.12.2024
 *      Author: LH
 */

#include "ExitingToSlide.h"
#include "PseudoEndStateItem.h"

void ExitingToSlide::entry() {
	LOG("[ExitingToSlide]  entry()")
    action->setPotentialDistanceTimer(data, g_calibrationValues.maxDistAtLb4);
}
void ExitingToSlide::exit() {
    action->deletePotentialDistanceTimer();
}

void ExitingToSlide::lightBarrier4(uint32_t val) {
    if(val == 1) {
    	LOG("[ExitingToSlide]: LB4 val: 1   item registered entering lb4")
    	action->unregisterAtMD();
        action->unregisterAtLB4();
        action->unregisterAtMotor(data->m_itemId);
        ItemPayload payload =  ItemPayload(data->m_itemId, data->m_itemType, data->m_height);
        action->send(LEAVING_MSG, payload);
        action->send(END_SLIDE_MSG, payload);
        leavingState();
        new(this) PseudoEndStateItem;
        enterByDefaultEntryPoint();
    }
}
void ExitingToSlide::lightBarrier2(uint32_t val){
	if(val == 0){
		//action->unregisterAtMD();
	}
}

void ExitingToSlide::timerEvent(uint32_t val) {
    if(action->checkPotentialDistance(data, g_calibrationValues.maxDistAtLb4) == false) { //TODO: PotentialDistance not implemented yet
        action->unregisterFromAll(data->m_itemId);
        ItemPayload itemPayload =  ItemPayload(data->m_itemId, data->m_itemType, data->m_height);
        ErrorPayload errorPayload;
        errorPayload.itemID = data->m_itemId;
        errorPayload.position = ErrorPayload::UNKNOWN;
        action->send(ERROR_ITEM_LOST, errorPayload);
        action->send(LEAVING_MSG, itemPayload);
        leavingState();
        new(this) PseudoEndStateItem;//TODO: Question: is this needed?
        enterByDefaultEntryPoint();
    } else if (action->checkPotentialDistance(data, g_calibrationValues.maxDistAtLb4)) {
            leavingState();
            new(this) ExitingToSlide;
            enterByDefaultEntryPoint();
    }
}
