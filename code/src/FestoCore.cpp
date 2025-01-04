/*
 * FestoCore.cpp
 *
 *  Created on: 20.12.2024
 *      Author: Nico
 */

#include "FestoCore.h"
#include "FestoDefines.h"

#define SAFE_DELETE(x)if (x != NULL) {LOG("[FestoCore] Deleting " << x); delete x;}

FestoCore::FestoCore() {
	m_dispatcher = new Dispatcher();
	LOG("[FestoCore] dispatcher created");

	m_decoder = new InterruptDecoder();
	LOG("[FestoCore] decoder created");

	g_actors = new Actors();
	LOG("[FestoCore] Actors created");

	m_lightBarrierSlideContext = new LightBarrierSlideContext();
	LOG("[FestoCore] LightBarrierSlideContext created");

	m_motorContext = new MotorContext();
	LOG("[FestoCore] motorContext created");

	m_heightSensor = new HeightSensor(m_motorContext);
	LOG("[FestoCore] heightSensor created");

	m_flipperContext = new FlipperContext(m_motorContext);
	LOG("[FestoCore] flipperContext created");
	// flipper test done //

	m_buttonContext = new ButtonContext();
	LOG("[FestoCore] buttonContext created");

	m_lightContext = new LightContext(g_actors);
	LOG("[FestoCore] lightContext created");

	// todo initialize the sensor cotexts
	m_sensorContextReferences = new SensorContextReferences();
	LOG("[FestoCore] sensorContextReferences created");

	m_machineFsmHandler = new MachineFsmHandler(*m_sensorContextReferences);
	LOG("[FestoCore] machineFsmHandler created");

	m_calibrationHandler = new CalibrationHandler(m_motorContext);
	LOG("[FestoCore] calibrationHandler created");

	//m_calibrator = new Calibrator(m_motorContext);
	//LOG("[FestoCore] calibrator created");

	m_connectionDeamonHandler = new ConnectionDaemonHandler();
	LOG("[FestoCore] connectionDeamonHandler created");
}

FestoCore::~FestoCore() {
	SAFE_DELETE(m_dispatcher);
	SAFE_DELETE(m_decoder);
	SAFE_DELETE(m_heightSensor);
	SAFE_DELETE(m_flipperContext);
	SAFE_DELETE(m_buttonContext);
	SAFE_DELETE(m_lightContext);
	SAFE_DELETE(m_sensorContextReferences);
	SAFE_DELETE(m_machineFsmHandler);
	SAFE_DELETE(m_motorContext);
	//SAFE_DELETE(m_calibrator);
	SAFE_DELETE(m_calibrationHandler);
	SAFE_DELETE(m_connectionDeamonHandler);
}

void FestoCore::run() {
	// polling e stop and sending their state to the dispatcher
	DispatcherClient client;

	Sensors sensors;
	if (!sensors.initSensors()) {
		LOG("[FestoCore::run] couldn't init sensors")
		exit(-1);
	}

	sensors.update();
	if (sensors.getEmergency()) {
		client.sendEvent(E_STOP, 1);
	}

//	testing flipper. this will be in calibration //
	//client.sendEvent(CALIBRATE_FLIPPER, 0);
//	client.sendEvent(HS_RAW_DATA_MODE, 1);


//	HeightSensor* heightSensor = NULL;
//	bool wasMetal = false;
//
//	client.subscribe(START_BUTTON);
//	client.subscribe(STOP_BUTTON);
//	client.subscribe(METAL);
//	while (true)
//	{
//		int type = client.listen().type;
//		if (type == START_BUTTON && heightSensor == NULL)
//		{
//			LOG("[FestoCore] Forward");
//			heightSensor = new HeightSensor();
//			sleep(0);
//			g_actors->driveForwardSlow();
//			g_actors->activateJunction();
//
//		}
//		else if (type == STOP_BUTTON && heightSensor != NULL)
//		{
//			LOG("[FestoCore] Stop")
//
//			heightSensor->stopMeasurement();
//			sleep(0);
//			*heightSensor->getLogFile() << "isMetal: " << (wasMetal ? "true" : "false");
//			wasMetal = false;
//			delete heightSensor;
//			heightSensor = NULL;
//			sleep(0);
//			g_actors->deactivateJunction();
//			g_actors->driveStop();
//			continue;
//		}
//		else if (type == METAL)
//		{
//			wasMetal = true;
//		}
//		else if (type == E_STOP
//				)
//		{
//			break;
//		}
//	}

	while(true) {sleep(1);}
}
