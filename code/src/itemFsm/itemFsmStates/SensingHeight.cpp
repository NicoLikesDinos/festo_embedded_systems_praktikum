/*
 * SensingHeight.cpp
 *
 *  Created on: 07.12.2024
 *      Author: LH
 */

#include "SensingHeight.h"

void SensingHeight::entry() {
    action->moveSlow();
}
void SensingHeight::exit() {
    action->moveFast();
}

