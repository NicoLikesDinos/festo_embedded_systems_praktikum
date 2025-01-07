/*
 * LightBarrierSlide.cpp
 *
 *  Created on: 20.12.2024
 *      Author: Nico
 */

#include "LightBarrierSlideContext.h"
#include "LightContext.h"
#include "../Events.h"
#include "../util.h"

LightBarrierSlideContext::LightBarrierSlideContext()
: m_slideFull(false), m_lightSetWasOn(false), SensorContext({LB4}, CONTEXT_NAME_LB4, ErrorPayload::LB4) {

}

LightBarrierSlideContext::~LightBarrierSlideContext() {
	// TODO Auto-generated destructor stub
}

void LightBarrierSlideContext::onEvent(Event event) {
	LOG("[LightBarrierSlideContext] Event:" << event.type << " value: " << event.value << " slideFull: " << m_slideFull << " lightWasOn " << m_lightSetWasOn);

	if (event.type == STD_TIMER_EXPIRED) {
		m_slideFull = true;
	}
	else if (event.type == LB4) {
		if (event.value == 1) {
			LOG("[LightBarrierSlideContext] m_blockedTimer.set(m_coid, 2000, -1);");
			m_blockedTimer.set(m_coid, 2000, -1);
		}
		else {
			m_slideFull = false;
			LOG("[LightBarrierSlideContext] m_blockedTimer.stop();");
			m_blockedTimer.stop();
		}
	}

	if (m_slideFull) {
		LOG("[LightBarrierSlideContext] sendEvent(SET_LIGHT, LIGHT_SLIDE_FULL);");
		sendEvent(SET_LIGHT, LIGHT_SLIDE_FULL);
		sendEvent(SLIDE_WARNIG, 1);
		m_lightSetWasOn = true;
	}
	else if (m_lightSetWasOn) {
		LOG("[LightBarrierSlideContext] sendEvent(SET_LIGHT, LIGHT_ERROR_CLR);");
		sendEvent(SLIDE_WARNIG, 0);
		sendEvent(SET_LIGHT, LIGHT_ERROR_CLR);
		m_lightSetWasOn = false;
	}
}

void LightBarrierSlideContext::onErrorClr() {
	onEvent({});
}
