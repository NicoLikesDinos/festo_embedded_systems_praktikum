/*
 * SensingHeight.cpp
 *
 *  Created on: 07.12.2024
 *      Author: LH
 */

#include "SensingHeight.h"
#include "MovingToJunction.h"

#define BELT_HEIGHT 6500
void SensingHeight::entry(){
	action->setInSensorTimer(data);
}
void SensingHeight::exit(){
	action->deleteInSensorTimer();
}
void SensingHeight::heightSensorSample(uint32_t val) {
    if(val != BELT_HEIGHT) { // TODO: maximale SChwankung raus finden
       action->addSample(data, val);
    } else if (val == BELT_HEIGHT){ //TODO siehe oben
       action->unregisterAtHS();
       action->registerAtMD();
       action->moveFast(data->m_itemId);

       leavingState();
       new(this) MovingToJunction;
       enterByDefaultEntryPoint();
    }
}

void SensingHeight::inSensorTimer(uint32_t val){
	action->checkInSensorDistance(data);
	leavingState();
	new(this) SensingHeight;
	enterByDefaultEntryPoint();
}

    


