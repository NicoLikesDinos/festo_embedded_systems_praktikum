/*
 * ActionsItemHandoverFestoTwo.cpp
 *
 *  Created on: 11.12.2024
 *      Author: Paul
 */

#include "ActionsItemHandoverFestoTwo.h"
#include "ItemHandoverFestoTwoFsmHandler.h"
//#include "ContextItemHandoverDataFestoTwo.h"
#include "../../global.h"

ActionsItemHandoverFestoTwo::ActionsItemHandoverFestoTwo(ItemHandoverFestoTwoFsmHandler *handler) {
	m_fsmHandler = handler;
}

ActionsItemHandoverFestoTwo::~ActionsItemHandoverFestoTwo() {
}

void ActionsItemHandoverFestoTwo::send(int type, int value) {
	if (InternalEvent::INTERNAL_EVENT_START < type && type < ControlEvent::CONTROL_EVENT_END){
		m_fsmHandler->sendEvent(type, value);
	}else{
		perror("ActionsItemHandoverFestoTwo::send: Invalid event type");
	}
}

void ActionsItemHandoverFestoTwo::syncBelt(BeltSpeed presentFestoOneBeltSpeed) {
	if (BeltSpeed::UNREGISTER <= presentFestoOneBeltSpeed && presentFestoOneBeltSpeed <= BeltSpeed::FAST){
		send(REQUEST_BELT_SPEED, presentFestoOneBeltSpeed);
	}else{
		perror("ActionsItemHandoverFestoTwo::syncBelt: Invalid speed requested");
	}
}

void ActionsItemHandoverFestoTwo::stopSyncBelt() {
	send(REQUEST_BELT_SPEED, BeltSpeed::UNREGISTER);
}

void ActionsItemHandoverFestoTwo::setPotentialDistanceTimer() {
	// TODO
}

void ActionsItemHandoverFestoTwo::deletePotentialDistanceTimer() {
	// TODO
}

void ActionsItemHandoverFestoTwo::checkPotentialDistance() {
	// TODO
}
