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

ActionsItemHandoverFestoTwo::ActionsItemHandoverFestoTwo(ItemHandoverFestoTwoFsmHandler *handler, MotorContext *motorContext) {
	m_fsmHandler = handler;
	m_motorContext = motorContext;
	m_timer = new Timer();
}

ActionsItemHandoverFestoTwo::~ActionsItemHandoverFestoTwo() {
	delete(m_timer);
}

void ActionsItemHandoverFestoTwo::send(int type, int value) {
	if (InternalEvent::INTERNAL_EVENT_START < type && type < ControlEvent::CONTROL_EVENT_END){
		m_fsmHandler->sendEvent(type, value);
	}else{
		perror("ActionsItemHandoverFestoTwo::send: Invalid event type");
	}
}

void ActionsItemHandoverFestoTwo::syncBelt(BeltSpeedMessage::BeltSpeed presentFestoOneBeltSpeed) {
	if (BeltSpeedMessage::UNREGISTER <= presentFestoOneBeltSpeed && presentFestoOneBeltSpeed <= BeltSpeedMessage::FAST){
		send(REQUEST_BELT_SPEED, presentFestoOneBeltSpeed);
	}else{
		perror("ActionsItemHandoverFestoTwo::syncBelt: Invalid speed requested");
	}
}

void ActionsItemHandoverFestoTwo::stopSyncBelt() {
	send(REQUEST_BELT_SPEED, BeltSpeedMessage::UNREGISTER);
}

void ActionsItemHandoverFestoTwo::setPotentialDistanceTimer(uint32_t ticksToGo, uint32_t ticksPerMS) {
	int coidHandler = m_fsmHandler->m_coid;
	if (ticksToGo >= 0){
		m_timer->set(coidHandler, (ticksToGo/ticksPerMS), -1);
	}else{
		perror("ActionsItemHandoverFestoTwo::setPotentialDistanceTimer: Negative value received");
	}
}

void ActionsItemHandoverFestoTwo::deletePotentialDistanceTimer() {
	m_timer->stop();
}

bool ActionsItemHandoverFestoTwo::checkPotentialDistance() {
	// TODO
	return true;
}
