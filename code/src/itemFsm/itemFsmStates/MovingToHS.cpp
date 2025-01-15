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
    action->setPotentialDistanceTimer(data, g_calibrationValues.maxDistAtHs);
//    LOG("[ItemFSM][MovingToHS]::entry")
}
void MovingToHS::exit() {
    action->deletePotentialDistanceTimer();
//    LOG("[ItemFSM][MovingToHS]::exit")
}
void MovingToHS::heightSensorSample(uint32_t val) {
	LOG("MovingToHS::heightSensorSample Val: " << val)

	if(!isInToleranceAbs<int>(val, g_calibrationValues.beltHeight, g_calibrationValues.digitPerMillimeter * 2, g_calibrationValues.digitPerMillimeter *2)) { // TODO: Um wie viel schwankt ADC wert maximal?
        if(action->validateDistance(data, g_calibrationValues.minDistAtHs)) { //TODO: validateDistance not implemented yet
            action->moveSlow(data->m_itemId);
            data->m_heightSensorSamples.push_back(val);//first height sensor sample
            action->setBeltCountInSensor(data);
            LOG("[MovingToHS]:: heightSensorSample startBEltcountInSensor: "<< data->m_startBeltCountInSensor)
            leavingState();
            new(this) SensingHeight;
            enterByDefaultEntryPoint();
        } else {
        	LOG("[ItemFSM][MovingToHS]::heightSensorSample validateDistance failed")
        	ErrorPayload payload;
        	payload.itemID = g_invalidItemId;
        	payload.position = ErrorPayload::HEIGHT_SENSOR;
            action->send(ERROR_UNEXPECTED_EVENT, payload);
            leavingState();
            new(this) MovingToHS;
            enterByDefaultEntryPoint();
        }
    }else{
    	LOG("[ItemFSM]MovingToHS::heightSensorSample Sample > beltHeight-300")
    }
}
void MovingToHS::timerEvent(uint32_t val) {
//	LOG("[ItemFSM][MovingToHS::timerEvent]")
    if(action->checkPotentialDistance(data, g_calibrationValues.maxDistAtHs) == false) { //TODO: PotentialDistance not implemented yet
        action->unregisterFromAll(data->m_itemId);
    	ErrorPayload payload;
        payload.itemID = data->m_itemId;
        payload.position = ErrorPayload::UNKNOWN;
        action->send(ERROR_ITEM_LOST, payload);
        ItemPayload itemPayload =  ItemPayload(data->m_itemId, data->m_itemType, data->m_height);
        action->send(LEAVING_MSG, itemPayload);

        leavingState();
        new(this) PseudoEndStateItem;//TODO: Question: is this needed?
        enterByDefaultEntryPoint();
    } else if (action->checkPotentialDistance(data, g_calibrationValues.maxDistAtHs)) {
    	 	LOG("[ItemFSM][MovingToHS::timerEvent] currentBeltCount: " << data->m_motorContext->getBeltCount())

            leavingState();
            new(this) MovingToHS;
            enterByDefaultEntryPoint();
    }
}
