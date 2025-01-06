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
	m_dispatcher = new Dispatcher();
	LOG("[FestoCore] dispatcher created");
	//sleep(3);


	m_decoder = new InterruptDecoder();
	LOG("[FestoCore] decoder created");
	//sleep(3);


	g_actors = new Actors();
	LOG("[FestoCore] Actors created");
	//sleep(3);


	m_lightBarrierSlideContext = new LightBarrierSlideContext();
	LOG("[FestoCore] LightBarrierSlideContext created");
	//sleep(3);


	m_motorContext = new MotorContext();
	LOG("[FestoCore] motorContext created");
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
	//sleep(3);


	m_machineFsmHandler = new MachineFsmHandler(*m_sensorContextReferences);
	LOG("[FestoCore] machineFsmHandler created");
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


	m_connectionDeamonHandler = new ConnectionDaemonHandler();
	LOG("[FestoCore] connectionDeamonHandler created");
	//sleep(5);


<<<<<<< Updated upstream
	//EventsGeneratorForTests eventGenerator;
	//eventGenerator.generateTestEvents();
=======
	m_motorContext->setSpeedFast(2);
	m_motorContext->setSpeedSlow(1);
	EventsGeneratorForTests eventGenerator;
	eventGenerator.generateTestEvents();
>>>>>>> Stashed changes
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





//@ -1,139 +1,156 @@
///*
// * FestoCore.cpp
// *
// *  Created on: 20.12.2024
// *      Author: Nico
// */
//
//#include "FestoCore.h"
//#include "FestoDefines.h"
//
//#define SAFE_DELETE(x)if (x != NULL) {LOG("[FestoCore] Deleting " << x); delete x;}
//
//FestoCore::FestoCore() {
//	m_dispatcher = new Dispatcher();
//	LOG("[FestoCore] dispatcher created");
//
//	m_decoder = new InterruptDecoder();
//	LOG("[FestoCore] decoder created");
//
//	g_actors = new Actors();
//	LOG("[FestoCore] Actors created");
//
//	m_lightBarrierSlideContext = new LightBarrierSlideContext();
//	LOG("[FestoCore] LightBarrierSlideContext created");
//
//	m_motorContext = new MotorContext();
//	LOG("[FestoCore] motorContext created");
//
//	//m_heightSensor = new HeightSensor(m_motorContext);
//	//LOG("[FestoCore] heightSensor created");
//
////	m_flipperContext = new FlipperContext();
////	LOG("[FestoCore] flipperContext created");
////	// flipper test done //
////
////	m_buttonContext = new ButtonContext();
////	LOG("[FestoCore] buttonContext created");
////
////	m_lightContext = new LightContext(g_actors);
////	LOG("[FestoCore] lightContext created");
////
////	// todo initialize the sensor cotexts
////	m_sensorContextReferences = new SensorContextReferences();
////	LOG("[FestoCore] sensorContextReferences created");
////
////	m_machineFsmHandler = new MachineFsmHandler(*m_sensorContextReferences);
////	LOG("[FestoCore] machineFsmHandler created");
////
////	m_calibrationHandler = new CalibrationHandler(m_motorContext);
////	LOG("[FestoCore] calibrationHandler created");
////
////	//m_calibrator = new Calibrator(m_motorContext);
////	//LOG("[FestoCore] calibrator created");
////
////	m_connectionDeamonHandler = new ConnectionDaemonHandler();
////	LOG("[FestoCore] connectionDeamonHandler created");
//
//	sleep(1);
//
//	m_client = new DispatcherClient();
//
//	Sensors sensors;
//	if (!sensors.initSensors()) {
//		LOG("[FestoCore] couldn't init sensors")
//		exit(-1);
//	}
//
//	sensors.update();
//	if (sensors.getEmergency()) {
//		m_client->sendEvent(E_STOP, 1);
//	}
//
//	//std::this_thread::yield();
//}
//
//FestoCore::~FestoCore() {
//	SAFE_DELETE(m_dispatcher);
//	SAFE_DELETE(m_decoder);
//	SAFE_DELETE(m_heightSensor);
//	SAFE_DELETE(m_flipperContext);
//	SAFE_DELETE(m_buttonContext);
//	SAFE_DELETE(m_lightContext);
//	SAFE_DELETE(m_sensorContextReferences);
//	SAFE_DELETE(m_machineFsmHandler);
//	SAFE_DELETE(m_motorContext);
//	//SAFE_DELETE(m_calibrator);
//	SAFE_DELETE(m_calibrationHandler);
//	SAFE_DELETE(m_connectionDeamonHandler);
//}
//
//void FestoCore::run() {
//	// polling e stop and sending their state to the dispatcher
//	DispatcherClient client;
//
//	m_motorContext->setSpeedSlow(1);
////
////	//client.sendEvent(HS_RAW_DATA_MODE, 1);
////	client.subscribe(HS_SAMPLE);
////
////	client.sendEvent(REQUEST_BELT_SPEED, BeltSpeedMessage(g_calibrationFsmId,BeltSpeedMessage::SLOW));
////
////	DispatcherClient::Event event = {};
////	while(true) {
////		event = client.listen();
////		LOG("[FestoCore] event.type " << event.type << " event.value " << event.value)
////	}
//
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
//
//	while(true) {sleep(1);}
//}
