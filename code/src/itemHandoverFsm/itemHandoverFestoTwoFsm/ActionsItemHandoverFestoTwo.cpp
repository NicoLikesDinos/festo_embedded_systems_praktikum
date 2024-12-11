/*
 * ActionsItemHandoverFestoTwo.cpp
 *
 *  Created on: 11.12.2024
 *      Author: Paul
 */

#include "ActionsItemHandoverFestoTwo.h"

#include "ItemHandoverFestoTwoFsmHandler.h"

ActionsItemHandoverFestoTwo::ActionsItemHandoverFestoTwo(ItemHandoverFestoTwoFsmHandler *handler) {
	m_fsmHandler = handler;
}

ActionsItemHandoverFestoTwo::~ActionsItemHandoverFestoTwo() {
}

void ActionsItemHandoverFestoTwo::send(int type, int value) {
	m_fsmHandler->sendEvent(type, value);
}

void syncBelt() {
	m_fsmHandler->sendEvent(type, value);
}

void stopSyncBelt() {
	m_fsmHandler->sendEvent(type, value);
}

void setPotentialDistanceTimer() {
	m_fsmHandler->sendEvent(type, value);
}

void deletePotentialDistanceTimer() {
	m_fsmHandler->sendEvent(type, value);
}

void checkPotentialDistance() {
	m_fsmHandler->sendEvent(type, value);
}

//void timerEvent() {
//	m_fsmHandler->sendEvent(type, value);
//}

