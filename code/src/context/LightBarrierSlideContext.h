/*
 * LightBarrierSlide.h
 *
 *  Created on: 20.12.2024
 *      Author: Nico
 */

#ifndef SRC_CONTEXT_LIGHTBARRIERSLIDE_H_
#define SRC_CONTEXT_LIGHTBARRIERSLIDE_H_

#include "SensorContext.h"
#include "../Timer.h"
#include "MotorContext.h"

class LightBarrierSlideContext : public SensorContext {
public:
	LightBarrierSlideContext(MotorContext * motorContext);
	virtual ~LightBarrierSlideContext();

private:
	bool m_slideFull;
	bool m_warningWasSent;
	MotorContext *m_motorContext;

	Timer m_blockedTimer;

	virtual void onEvent(Event event);
	virtual void onErrorClr();
};

#endif /* SRC_CONTEXT_LIGHTBARRIERSLIDECONTEXT_H_ */
