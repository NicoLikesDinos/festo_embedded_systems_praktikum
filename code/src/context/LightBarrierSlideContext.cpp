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
#include "../global.h"


LightBarrierSlideContext::LightBarrierSlideContext(MotorContext * motorContext)
: SensorContext({LB4}, CONTEXT_NAME_LB4, ErrorPayload::LB4), m_slideFull(false), m_warningWasSent(false), m_motorContext(motorContext), m_blockedTimer() {

}

LightBarrierSlideContext::~LightBarrierSlideContext() {
	// TODO Auto-generated destructor stub
}

void LightBarrierSlideContext::onEvent(Event event) {
	LOG("[LightBarrierSlideContext] Event:" << event.type << " value: " << event.value << " slideFull: " << m_slideFull << " lightWasOn " << m_warningWasSent);

	if (event.type == STD_TIMER_EXPIRED) {

		m_slideFull = true;
	}
	else if (event.type == LB4) {
		if (event.value == 1) {
			uint32_t warningTime = m_motorContext->beltCountToMSEstimate( (g_calibrationValues.minBeltCountF1NextItem - (g_calibrationValues.itemLength/2)) );
			LOG("[LightBarrierSlideContext] m_blockedTimer.set(m_coid, warningTime, -1); warningTimeMS: " << warningTime);
			m_blockedTimer.set(m_coid, warningTime, -1);
		}
		else {
			m_slideFull = false;
			LOG("[LightBarrierSlideContext] m_blockedTimer.stop();");
			m_blockedTimer.stop();
		}
	}

	if (!m_errorState) {
		if (m_slideFull) {
			LOG("[LightBarrierSlideContext] sendEvent(SET_LIGHT, LIGHT_SLIDE_FULL);");
			sendEvent(SET_LIGHT, LIGHT_SLIDE_FULL);
			sendEvent(SLIDE_WARNIG, 1);
			m_warningWasSent = true;
		}
		else if (m_warningWasSent) {
			LOG("[LightBarrierSlideContext] sendEvent(SET_LIGHT, LIGHT_ERROR_CLR);");
			sendEvent(SLIDE_WARNIG, 0);
			sendEvent(SET_LIGHT, LIGHT_ERROR_CLR);
			m_warningWasSent = false;
		}
	}else{
		if (m_slideFull) {
			sendEvent(SLIDE_WARNIG, 1);
		}else if (m_warningWasSent) {
			sendEvent(SLIDE_WARNIG, 0);
		}
	}
}

void LightBarrierSlideContext::onErrorClr() {
	onEvent({});
}
