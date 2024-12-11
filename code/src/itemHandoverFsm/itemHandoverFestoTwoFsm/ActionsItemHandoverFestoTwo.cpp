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

void ActionsItemHandoverFestoTwo::syncBelt() {
	// TODO
}

void ActionsItemHandoverFestoTwo::stopSyncBelt() {
	// TODO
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
