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
	m_startBeltCount = 0;
}

ActionsItemHandoverFestoTwo::~ActionsItemHandoverFestoTwo() {
	delete(m_timer);
}

void ActionsItemHandoverFestoTwo::send(int type, int value) {
	LOG("[ActionsItemHandoverFestoTwo] Action - send")
	if (InternalEvent::INTERNAL_EVENT_START < type && type < ControlEvent::CONTROL_EVENT_END){
		m_fsmHandler->sendEvent(type, value);
	}else{
		perror("ActionsItemHandoverFestoTwo::send: Invalid event type");
	}
}

void ActionsItemHandoverFestoTwo::syncBelt(BeltSpeedMessage::BeltSpeed presentFestoOneBeltSpeed) {
	LOG("[ActionsItemHandoverFestoTwo] Action - syncBelt")
	if (BeltSpeedMessage::STOP <= presentFestoOneBeltSpeed && presentFestoOneBeltSpeed <= BeltSpeedMessage::FAST){
		send(REQUEST_BELT_SPEED, BeltSpeedMessage(g_itemHandoverFsmId, presentFestoOneBeltSpeed));
	}else{
		perror("ActionsItemHandoverFestoTwo::syncBelt: Invalid speed requested");
	}
}

void ActionsItemHandoverFestoTwo::stopSyncBelt() {
	LOG("[ActionsItemHandoverFestoTwo] Action - stopSyncBelt")
	send(REQUEST_BELT_SPEED, BeltSpeedMessage(g_itemHandoverFsmId, BeltSpeedMessage::UNREGISTER));
}

void ActionsItemHandoverFestoTwo::setPotentialDistanceTimer() {
	LOG("[ActionsItemHandoverFestoTwo] Action - setPotentialDistanceTimer")
	int32_t ticksRemaining = g_calibrationValues.maxDistAtLb1 - (m_motorContext->getBeltCount() - m_startBeltCount)+ (g_calibrationValues.itemLength);
	LOG("[ActionsItemHandoverFestoTwo] Action - setPotentialDistanceTimer - ticksRemaining: " << ticksRemaining)
	if (ticksRemaining >= 0){
		uint32_t timeTillNextTimeEvent = m_motorContext->beltCountToMSEstimate(ticksRemaining);
		int coidHandler = m_fsmHandler->m_coid;
		m_timer->set(coidHandler, timeTillNextTimeEvent, -1);
	}else{
		perror("ActionsItemHandoverFestoTwo::setPotentialDistanceTimer: Item lost");
	}
}

void ActionsItemHandoverFestoTwo::deletePotentialDistanceTimer() {
	LOG("[ActionsItemHandoverFestoTwo] Action - deletePotentialDistanceTimer")
	m_timer->stop();
}

bool ActionsItemHandoverFestoTwo::checkPotentialDistance() {
	LOG("[ActionsItemHandoverFestoTwo] Action - checkPotentialDistance")
	return g_calibrationValues.maxDistAtLb1 + (g_calibrationValues.itemLength) >= (m_motorContext->getBeltCount() - m_startBeltCount);
}

void ActionsItemHandoverFestoTwo::setStartBeltCount() {
	LOG("[ActionsItemHandoverFestoTwo] Action - setStartBeltCount")
	m_startBeltCount = m_motorContext->getBeltCount();
}
