/*
 * SensingHeight.cpp
 *
 *  Created on: 07.12.2024
 *      Author: LH
 */

#include "SensingHeight.h"
#include "MovingToJunction.h"
#include "PseudoEndStateItem.h"

#define BELT_HEIGHT 6500
void SensingHeight::entry(){
	action->setInSensorTimer(data);
	LOG("[SensingHeight]::entry")
}
void SensingHeight::exit(){
	action->deleteInSensorTimer();
	LOG("[SensingHeight]::exit")

}
void SensingHeight::heightSensorSample(uint32_t val) {
    if(val <  g_calibrationValues.beltHeight - 150) { // TODO: maximale SChwankung raus finden
       action->addSample(data, val);
       LOG("SensingHeight::heightSensorSample val != Belt")
       leavingState();
       new(this) SensingHeight;
       enterByDefaultEntryPoint();

    } else {
       action->unregisterAtHS();
       action->registerAtMD();
       action->moveFast(data->m_itemId);
       //action->printHeightValues(data);
       LOG("SensingHeight::heightSensorSample val == Belt")

       leavingState();
       new(this) MovingToJunction;
       enterByDefaultEntryPoint();
    }
}

void SensingHeight::inSensorTimer(uint32_t val){
	if(action->checkInSensorDistance(data)){
		LOG("SensingHeight::inSensorTimer checkInSensorDistance OK")
		leavingState();
		new(this) SensingHeight;
		enterByDefaultEntryPoint();
	} else {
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

    


