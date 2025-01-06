/*
 * ActionsItemHandoverFestoOne.cpp
 *
 *  Created on: 08.12.2024
 *      Author: Paul
 */

#include "ActionsItemHandoverFestoOne.h"
#include "ItemHandoverFestoOneFsmHandler.h"

ActionsItemHandoverFestoOne::ActionsItemHandoverFestoOne(ItemHandoverFestoOneFsmHandler *handler) {
	m_fsmHandler = handler;
}

ActionsItemHandoverFestoOne::~ActionsItemHandoverFestoOne() {
}

void ActionsItemHandoverFestoOne::send(int type, int value) {
	LOG("[ActionsItemHandoverFestoOne] Action - send")
	m_fsmHandler->sendEvent(type, value);
}
