/*
 *  MovingToHS.cpp
 *
 *  Created on: 07.12.2024
 *      Author: LH
 */

#include "MovingToHS.h"
#include "SensingHeight.h"
#include "PseudoEndStateItem.h"

#define BELT_HEIGHT 6500

void MovingToHS::entry() {
    action->setPotentialDistanceTimer(data, g_calibrationValues.minDistAtHs);
    LOG("[MovingToHS]::entry")
}
void MovingToHS::exit() {
    action->deletePotentialDistanceTimer();
    LOG("[MovingToHS]::exit")
}
void MovingToHS::heightSensorSample(uint32_t val) {
	LOG("MovingToHS::heightSensorSample Val: " << val)

	if(val < g_calibrationValues.beltHeight-300) { // TODO: Um wie viel schwankt ADC wert maximal?
        if(action->validateDistance(data, g_calibrationValues.minDistAtHs)) { //TODO: validateDistance not implemented yet
            action->moveSlow(data->m_itemId);
            data->m_heightSensorSamples.push_back(val);//first height sensor sample
            action->setBeltCountInSensor(data);
            leavingState();
            new(this) SensingHeight;
            enterByDefaultEntryPoint();
        } else {
        	LOG("MovingToHS::heightSensorSample Sample > beltHeight-300")
        	ErrorPayload payload;
        	payload.itemID = g_invalidItemId;
        	payload.position = ErrorPayload::HEIGHT_SENSOR;
            action->send(ERROR_UNEXPECTED_EVENT, payload);
            leavingState();
            new(this) MovingToHS;
            enterByDefaultEntryPoint();
        }
    }
}
void MovingToHS::timerEvent(uint32_t val) {
	LOG("[MovingToHS::timerEvent]")
    if(action->checkPotentialDistance(data, g_calibrationValues.maxDistAtHs) == false) { //TODO: PotentialDistance not implemented yet
        action->unregisterFromAll(data->m_itemId);
    	ErrorPayload payload;
        payload.itemID = data->m_itemId;
        payload.position = ErrorPayload::HEIGHT_SENSOR;
        action->send(ERROR_ITEM_LOST, payload);
        ItemPayload itemPayload =  ItemPayload(data->m_itemId, data->m_itemType, data->m_height);
        action->send(LEAVING_MSG, itemPayload);
        leavingState();
        new(this) PseudoEndStateItem;//TODO: Question: is this needed?
        enterByDefaultEntryPoint();
    } else if (action->checkPotentialDistance(data, g_calibrationValues.maxDistAtHs)) {
    	 	LOG("[MovingToHS::timerEvent] currentBeltCount: " << data->m_motorContext->getBeltCount())

            leavingState();
            new(this) MovingToHS;
            enterByDefaultEntryPoint();
    }
}
