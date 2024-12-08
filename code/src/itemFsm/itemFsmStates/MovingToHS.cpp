/*
 *  MovingToHS.cpp
 *
 *  Created on: 07.12.2024
 *      Author: LH
 */

#include "MovingToHS.h"

void MovingToHS::entry() {
    action->setPotentialDistanceTimer();
}
void MovingToHS::exit() {
    action->deletePotentialDistanceTimer();
}
void MovingToHS::heightSensorSample(uint32_t val) {
    if(val =! "BeltHeight") { // TODO: BeltHeight not implemented yet
        if(validateDistance() == "ok") { //TODO: validateDistance not implemented yet
            action->moveSlow();
            leavingState();
            data->heightSensorSamples.push_back(val);//first height sensor sample
            new(this) SensingHeight;
            enterByDefaultEntryPoint();
        } else {
            action->send(Event::ERROR_UNEXPECTED_EVENT);
        }
    }
}
void MovingToHS::timerEvent(uint32_t val) {
    if(checkPotentialDistance() != true) { //TODO: PotentialDistance not implemented yet
        action->unregisterFromAll();
        action->send(Event::ERRPR_ITEM_LOST);
        action->send(Event::LEAVING_MSG);
        leavingState();
        new(this) PseudoEndStateItem;//TODO: Question: is this needed?
    } else if (checkPotentialDistance() == true) {
            leavingState();
            new(this) SensingHeight;
            enterByDefaultEntryPoint();
    }
}