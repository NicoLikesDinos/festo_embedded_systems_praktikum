/*
 * FestoCore.cpp
 *
 *  Created on: 20.12.2024
 *      Author: Nico
 */

#include "FestoCore.h"
#include "FestoDefines.h"
#include "EventsGeneratorForTests.h"

#define SAFE_DELETE(x)if (x != NULL) {LOG("[FestoCore] Deleting " << x); delete x;}

FestoCore::FestoCore() {

	g_actors = new Actors();
	g_actors->deactivateJunction();
	g_actors->driveStop();
	g_actors->lampQ1Off();
	g_actors->lampQ2Off();
	g_actors->lampResetOff();
	g_actors->lampStartOff();
	g_actors->lightGreenOff();
	g_actors->lightYellowOff();
	g_actors->lightRedOff();
	g_actors->update();
	LOG("[FestoCore] Actors created");
	sleep(1);


	m_dispatcher = new Dispatcher();
	LOG("[FestoCore] dispatcher created");
	//sleep(3);


	m_decoder = new InterruptDecoder();
	LOG("[FestoCore] decoder created");
	//sleep(3);


	m_motorContext = new MotorContext();
	LOG("[FestoCore] motorContext created");
	//sleep(3);


	m_lightBarrierSlideContext = new LightBarrierSlideContext(m_motorContext);
	LOG("[FestoCore] LightBarrierSlideContext created");
	//sleep(3);


	m_heightSensor = new HeightSensor(m_motorContext);
	LOG("[FestoCore] heightSensor created");
	//sleep(3);


	m_flipperContext = new FlipperContext(m_motorContext);
	LOG("[FestoCore] flipperContext created");
	//sleep(3);

	// flipper test done //

	m_buttonContext = new ButtonContext();
	LOG("[FestoCore] buttonContext created");
	//sleep(3);


	m_lightContext = new LightContext(g_actors);
	LOG("[FestoCore] lightContext created");
	//sleep(3);


	// todo initialize the sensor cotexts
	m_sensorContextReferences = new SensorContextReferences();
	m_sensorContextReferences->lb1 = new SensorContext({LB1}, "LB1", ErrorPayload::Positions::LB1);
	m_sensorContextReferences->lb2 = new SensorContext({LB2}, "LB2", ErrorPayload::Positions::LB2);
	m_sensorContextReferences->lb3 = new SensorContext({LB3}, "LB3", ErrorPayload::Positions::LB3);
	m_sensorContextReferences->lb4 = m_lightBarrierSlideContext;
	m_sensorContextReferences->heightSensor = new SensorContext({HS_SAMPLE}, "HS", ErrorPayload::Positions::HEIGHT_SENSOR);
	m_sensorContextReferences->metalDetector= new SensorContext({METAL}, "MD", ErrorPayload::Positions::METAL_DETECTOR);
	LOG("[FestoCore] sensorContextReferences created");
	sleep(1);

	//sleep(3);

	m_calibrationHandler = new CalibrationHandler(m_motorContext);
	LOG("[FestoCore] calibrationHandler created");
	//sleep(3);


	m_itemSequenceHandler = new ItemSequenceHandler(m_motorContext);
	LOG("[FestoCore] itemSequenceHandler created");
	//sleep(3);


	if(g_isFesto1){
		m_itemHandoverFesto1 = new ItemHandoverFestoOneFsmHandler();
		m_itemHandoverFesto2 = nullptr;
		LOG("[FestoCore] m_itemHandoverFesto1 created");
	}else{
		m_itemHandoverFesto1 = nullptr;
		m_itemHandoverFesto2 = new ItemHandoverFestoTwoFsmHandler(m_motorContext);
		LOG("[FestoCore] m_itemHandoverFesto2 created");
	}
	//sleep(3);

	m_machineFsmHandler = new MachineFsmHandler(*m_sensorContextReferences, m_motorContext);
	LOG("[FestoCore] machineFsmHandler created");

	m_connectionDeamonHandler = new ConnectionDaemonHandler();
	LOG("[FestoCore] connectionDeamonHandler created");
	//sleep(5);

	sleep(1);
/*	m_motorContext->setSpeedFast(2);
	m_motorContext->setSpeedSlow(1);
	EventsGeneratorForTests eventGenerator;
	eventGenerator.generateTestEvents();
	*/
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
	SAFE_DELETE(m_calibrationHandler);
	SAFE_DELETE(m_itemSequenceHandler);
	SAFE_DELETE(m_itemHandoverFesto1);
	SAFE_DELETE(m_itemHandoverFesto2);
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

	if (!sensors.getEmergency()) {
		client.sendEvent(CALIBRATE_FLIPPER);
	}
	else {
		writeInvalidCalibrationData();
	}

////	testing flipper. this will be in calibration //
//	//client.sendEvent(CALIBRATE_FLIPPER, 0);
////	client.sendEvent(HS_RAW_DATA_MODE, 1);
//
//	HeightSensor* heightSensor = NULL;
//	bool wasMetal = false;
//
//	m_client->subscribe(START_BUTTON);
//	m_client->subscribe(STOP_BUTTON);
//	m_client->subscribe(METAL);
//	while (true)
//	{
//		int type = m_client->listen().type;
//		if (type == START_BUTTON && heightSensor == NULL)
//		{
//			LOG("[FestoCore] Forward");
//			heightSensor = new HeightSensor(m_motorContext);
//			sleep(0);
//			m_client->sendEvent(REQUEST_BELT_SPEED, BeltSpeedMessage(g_calibrationFsmId,BeltSpeedMessage::SLOW));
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
//			m_client->sendEvent(REQUEST_BELT_SPEED, BeltSpeedMessage(g_calibrationFsmId,BeltSpeedMessage::STOP));
//			continue;
//		}
//		else if (type == METAL)
//		{
//			wasMetal = true;
//		}
//		else if (type == E_STOP)
//		{
//			break;
//		}
//	}

	while(true) {sleep(1);}
}
