/*
 * ActionsItemHandoverFestoOne.cpp
 *
 *  Created on: 08.12.2024
 *      Author: Paul
 */

#include "ActionsItemHandoverFestoOne.h"

ActionsItemHandoverFestoOne::ActionsItemHandoverFestoOne() {
}

ActionsItemHandoverFestoOne::~ActionsItemHandoverFestoOne() {
}

void ActionsItemHandoverFestoOne::send(Event event, int value = 0) {
	sendEvent(event.type, value);
}