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
}
void MovingToHS::exit() {
    action->deletePotentialDistanceTimer();
}
void MovingToHS::heightSensorSample(uint32_t val) {
    if(val != g_calibrationValues.beltHeight) { // TODO: Um wie viel schwankt ADC wert maximal?
        if(action->validateDistance(data, g_calibrationValues.minDistAtHs)) { //TODO: validateDistance not implemented yet
            action->moveSlow(data->m_itemId);
            data->m_heightSensorSamples.push_back(val);//first height sensor sample
            leavingState();
            new(this) SensingHeight;
            enterByDefaultEntryPoint();
        } else {
        	ErrorPayload payload;
        	payload.itemID = data->m_itemId;
        	payload.position = ErrorPayload::HEIGHT_SENSOR;
            action->send(ERROR_UNEXPECTED_EVENT, payload);
            leavingState();
            new(this) MovingToHS;
            enterByDefaultEntryPoint();
        }
    }
}
void MovingToHS::timerEvent(uint32_t val) {
    if(action->checkPotentialDistance(data, g_calibrationValues.maxDistAtHs) == false) { //TODO: PotentialDistance not implemented yet
        action->unregisterFromAll();
        action->send(ERROR_ITEM_LOST);
        action->send(LEAVING_MSG);
        leavingState();
        new(this) PseudoEndStateItem;//TODO: Question: is this needed?
        enterByDefaultEntryPoint();
    } else if (action->checkPotentialDistance(data, g_calibrationValues.maxDistAtHs)) {
            leavingState();
            new(this) MovingToHS;
            enterByDefaultEntryPoint();
    }
}
