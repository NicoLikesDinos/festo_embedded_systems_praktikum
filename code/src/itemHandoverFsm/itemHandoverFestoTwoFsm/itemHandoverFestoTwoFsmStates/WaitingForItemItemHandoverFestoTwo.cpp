/*
 * WaitingForItemItemHandoverFestoTwo.cpp
 *
 *  Created on: 11.12.2024
 *      Author: infwfn966
 */

#include "WaitingForItemItemHandoverFestoTwo.h"

void WaitingForItemItemHandoverFestoTwo::entry() {
    action->setPotentialDistanceTimer();
}
void WaitingForItemItemHandoverFestoTwo::exit() {
    action->deletePotentialDistanceTimer();
}
