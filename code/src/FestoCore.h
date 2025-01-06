/*
 * FestoCore.h
 *
 *  Created on: 20.12.2024
 *      Author: Nico
 */

#ifndef SRC_FESTOCORE_H_
#define SRC_FESTOCORE_H_

#include <iostream>
#include <stdint.h>
#include <chrono>
#include <vector>
#include <algorithm>
#include <cmath>
#include <sys/mman.h>
#include <hw/inout.h>
#include <sys/neutrino.h>
#include <sys/dispatch.h>
#include <gtest/gtest.h>

#include "Actors.h"
#include "Sensors.h"
#include "InterruptDecoder.h"
#include "HeightSensor.h"
#include "Dispatcher.h"
#include "DispatcherClient.h"
#include "context/SensorContext.h"
#include "context/MotorContext.h"
#include "context/ButtonContext.h"
#include "context/SensorContext.h"
#include "context/FlipperContext.h"
#include "Timer.h"

#include "global.h"
#include "util.h"

#include"calibrationFsm/CalibrationHandler.h"
#include "machineFsm/MachineFsmHandler.h"
#include "ConnectionDaemon/ConnectionDaemonHandler.h"
#include "itemFsm/ItemFsmHandler.h"
#include "ItemSequence/ItemSequenceHandler.h"
#include "itemHandoverFsm/itemHandoverFestoOneFsm/ItemHandoverFestoOneFsmHandler.h"
#include "itemHandoverFsm/itemHandoverFestoTwoFsm/ItemHandoverFestoTwoFsmHandler.h"
#include "context/LightContext.h"
#include "context/LightBarrierSlideContext.h"

class FestoCore {
public:
	FestoCore();
	virtual ~FestoCore();

	void run();

private:
	Dispatcher* m_dispatcher;
	InterruptDecoder* m_decoder;

	HeightSensor* m_heightSensor;

	FlipperContext* m_flipperContext;
	ButtonContext* m_buttonContext;
	LightContext* m_lightContext;
	LightBarrierSlideContext* m_lightBarrierSlideContext;
	MotorContext* m_motorContext;
	SensorContextReferences* m_sensorContextReferences;

	MachineFsmHandler* m_machineFsmHandler;
	ConnectionDaemonHandler* m_connectionDeamonHandler;
	CalibrationHandler* m_calibrationHandler;
	ItemSequenceHandler* m_itemSequenceHandler;
	ItemHandoverFestoOneFsmHandler* m_itemHandoverFesto1;
	ItemHandoverFestoTwoFsmHandler* m_itemHandoverFesto2;

	DispatcherClient* m_client;

	static void safeDelete();
};

#endif /* SRC_FESTOCORE_H_ */
