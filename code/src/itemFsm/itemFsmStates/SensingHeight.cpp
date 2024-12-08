/*
 * SensingHeight.cpp
 *
 *  Created on: 07.12.2024
 *      Author: LH
 */

#include "SensingHeight.h"

void SensingHeight::heightSensorSample(uint32_t val) {
    if(val =! "BeltHeight") { // TODO: BeltHeight not implemented yet
       action->addSample();
    } else if (val == "BeltHeight"){
        action->unregisterAtHS();
        atcion->registerAtMD();
        action->moveFast();
        
        leavingState();
        new(this) MovingToJunction;
        enterByDefaultEntryPoint();
    }
    
}

