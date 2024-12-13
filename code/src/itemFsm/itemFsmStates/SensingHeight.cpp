/*
 * SensingHeight.cpp
 *
 *  Created on: 07.12.2024
 *      Author: LH
 */

#include "SensingHeight.h"
#include "MovingToJunction.h"

#define BELT_HEIGHT 6500

void SensingHeight::heightSensorSample(uint32_t val) {
    if(val != BELT_HEIGHT) { // TODO: BeltHeight not implemented yet
       action->addSample(data, val);
    } else if (val == BELT_HEIGHT){
        action->unregisterAtHS();
        action->registerAtMD();
        action->moveFast(data->m_itemId);
        
        leavingState();
        new(this) MovingToJunction;
        enterByDefaultEntryPoint();
    }
    
}

