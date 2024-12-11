//#include <iostream>
//#include <stdint.h>
//#include <chrono>
//#include <sys/mman.h>
//#include <hw/inout.h>
//#include <sys/neutrino.h>
//#include <sys/dispatch.h>
//#include <gtest/gtest.h>
//
//#include "Actors.h"
//#include "Sensors.h"
//#include "InterruptDecoder.h"
//#include "HeightSensor.h"
//#include "Dispatcher.h"
//#include "DispatcherClient.h"
//#include "context/SensorContext.h"
//#include "context/MotorContext.h"
//#include "context/SensorContext.h"
//#include "Item.h"
//#include "Timer.h"
//
//#include "global.h"
//
//
//bool pusherTest(Sensors* sensors, Actors* actors) {
//	actors->deactivateJunction();
//	actors->update();
//	sensors->update();
//	return sensors->getMetalDetectJunction();
//}
//
//class TestClient : DispatcherClient {
//private:
//	Timer m_timer;
//
//public:
//	void sendExternalEvent(int value) {
//		std::cout << "[TestClient] send external event. type " << TEST_EXT << " value " << value << std::endl;
//		sendEvent(TEST_EXT, value);
//	}
//
//	void subscribeToEvent(int event) {
//		subscribe(event);
//	}
//
//	void receiveEvent() {
//		Actors actors;
//		Event event = listen();
//		if (event.value)
//		{
//			actors.driveForward();
//		}
//		else {
//			actors.driveStop();
//		}
//		actors.update();
//
//		std::cout << "[TestClient] received external event. type " << event.type << " value " << event.value << std::endl;
//	}
//
//	void sendTestEvent() {
//		std::cout << "[TestClient] Sende Event " << _PULSE_CODE_MINAVAIL + 1 << " mit Wert " << 187 << " an den Dispatcher" << std::endl;
//		sendEvent(_PULSE_CODE_MINAVAIL + 1, 187);
//
//		std::cout << "[TestClient] Sende Event " << _PULSE_CODE_MINAVAIL + 4 << " mit Wert 0x" << std::hex << 0xAFFE << " an den Dispatcher" << std::endl;
//		sendEvent(_PULSE_CODE_MINAVAIL + 4, 0xAFFE);
//	}
//
//	void handleEvents() {
//		std::cout << "[TestClient] Subscribe auf event " << _PULSE_CODE_MINAVAIL + 3 << std::endl;
//		subscribe(_PULSE_CODE_MINAVAIL + 3);
//
//		std::cout << "[TestClient] Subscribe auf event " << _PULSE_CODE_MINAVAIL + 4 << std::endl;
//		subscribe(_PULSE_CODE_MINAVAIL + 4);
//
//		std::cout << "[TestClient] Starte mit listen..." << std::endl;
//
//		// kleine schleife, weil wir zwei test events schicken
//		for (int i = 0; i < 2; i++)
//		{
//			Event event = listen();
//
//			std::cout << "[TestClient] Event recieved" << std::endl;
//
//			switch (event.type)
//			{
//			case _PULSE_CODE_MINAVAIL + 3:
//				std::cout << "[TestClient] Handle event. Type " << event.type << std::endl;
//				break;
//			case _PULSE_CODE_MINAVAIL + 4:
//				std::cout << "[TestClient] Handle different event. Type " << event.type << " value 0x" << std::hex << event.value << std::endl;
//			}
//		}
//
//		std::cout << "[TestClient] Unsubscribe von event " << _PULSE_CODE_MINAVAIL + 3 << std::endl;
//		unsubscribe(_PULSE_CODE_MINAVAIL + 3);
//
//		std::cout << "[TestClient] Unsubscribe von event " << _PULSE_CODE_MINAVAIL + 4 << std::endl;
//		unsubscribe(_PULSE_CODE_MINAVAIL + 4);
//	}
//
//	void interruptTest() {
//		for (int i = 1; i < 11; i++) {
//			subscribe(_PULSE_CODE_MINAVAIL + i);
//		}
//
//		while (true) {
//			Event event = listen();
//
//			if (event.type == KILL_THREAD) {
//				std::cout << "[TestClient] Kill message received" << std::endl;
//				break;
//			}
//
//			std::cout << "[TestClient] Event received " << event.type << " value " << event.value << std::endl;
//		}
//	}
//
//	Event jankyListen() {
//		return listen();
//	}
//
//	void stopThread() {
//		kill();
//	}
//
//	void testTimer() {
//		auto startTime = std::chrono::system_clock::now();
//		m_timer.set(m_coid, 5000, 1000);
//		std::cout << "[TestClient] timer set" << std::endl;
//
//		Event event = listen();
//		if (event.type == STD_TIMER_EXPIRED) {
//			auto stopTime = std::chrono::system_clock::now();
//			auto periode = std::chrono::duration_cast<std::chrono::milliseconds>(stopTime - startTime).count();
//			std::cout << "[TestClient] timer expired for the first time after " << periode << "ms" << std::endl;
//		}
//
//		startTime = std::chrono::system_clock::now();
//
//		event = listen();
//		if (event.type == STD_TIMER_EXPIRED) {
//			auto stopTime = std::chrono::system_clock::now();
//			auto periode = std::chrono::duration_cast<std::chrono::milliseconds>(stopTime - startTime).count();
//			std::cout << "[TestClient] timer expired for the second time after " << periode << "ms" << std::endl;
//		}
//
//		m_timer.stop();
//		std::cout << "[TestClient] timer stopped" << std::endl;
//	}
//};
//
//void DispatcherTest() {
//	std::cout << "[DispatcherTest] == Dispatcher Test ==" << std::endl;
//
//	Dispatcher dispatcher;
//
//	sleep(1);
//
//	//TestClient client1;
//	//std::thread clientThread = std::thread(&TestClient::handleEvents, &client1);
//
//	SensorContext context({1, 4}, "testContext", ErrorPayload::Positions::UNKNOWN);
//
//	sleep(1);
//
//	TestClient client2;
//	client2.sendTestEvent();
//
//	sleep(1);
//
//
//	//client1.stopThread();
//	//clientThread.join();
//
//	std::cout << "[DispatcherTest] == Dispatcher Test Ende ==" << std::endl;
//	return;
//}
//
//void DecoderTest() {
//	Dispatcher dispatcher;
//	InterruptDecoder Decoder;
//	Decoder.initInerruptDecoder();
//	Decoder.runInterruptDecoder();
//
//	TestClient client;
//	std::thread clientThread  = std::thread(&TestClient::interruptTest, &client);
//
//	std::cout << "[DecoderTest] Decoder and TestClient running" << std::endl;
//
//	sleep(100);
//
//	client.stopThread();
//	clientThread.join();
//}
//
//void ExternalEventOutTest() {
//	std::cout << "[ExternalEventOutTest] Starting..." << std::endl;
//	Dispatcher dispatcher;
//
//	InterruptDecoder Decoder;
//	Decoder.initInerruptDecoder();
//	Decoder.runInterruptDecoder();
//
//	TestClient client;
//	client.subscribeToEvent(START_BUTTON);
//	for (int i = 0; ; i++) {
//		DispatcherClient::Event event = client.jankyListen();
//		if (event.type == START_BUTTON)
//		{
//			client.sendExternalEvent(event.value);
//		}
//	}
//}
//
//void ExternalEventInTest() {
//	std::cout << "[ExternalEventInTest] Starting..." << std::endl;
//	Dispatcher dispatcher;
//	TestClient client;
//
//	client.subscribeToEvent(TEST_EXT);
//	while (true) {
//		client.receiveEvent();
//	}
//}
//
//void TimerTest() {
//	std::cout << "[TimerTest] == Timer Test ==" << std::endl;
//
//	Dispatcher dispatcher;
//	TestClient client;
//	client.testTimer();
//
//	std::cout << "[TimerTest] == Timer Test ==" << std::endl;
//}
//
//int main(int argc, char** argv) {
//	printf("jetzt\n");
//	sleep(10);
//	printf("jetzt\n");
//
//    if (argc < 2) {
//        printf("Usage %s -festo1 | -festo2\nEdit launch configuration -> Arguments: \"-festo1 | -festo2\"", argv[0]);
//        return -1;
//    }
//    else if (strcmp(argv[1], "-festo1") == 0) {
//    	isFesto1 = true;
//    	isFesto2 = false;
//    	festoNumber = 1;
//    	system("gns -s -Q");
//    }
//    else if (strcmp(argv[1], "-festo2") == 0) {
//    	isFesto1 = false;
//    	isFesto2 = true;
//    	festoNumber = 2;
//    	system("gns -Q");
//    }
//    else {
//        printf("Usage %s -festo1 | -festo2 \nEdit launch configuration -> Arguments: \"-festo1 | -festo2\"", argv[0]);
//        return -1;
//    }
//
//	std::cout << "[Main] Hello World from FESTO_" << festoNumber << "!" << std::endl;
//
//	TimerTest();
//
//	if (isFesto1) {
//		ExternalEventOutTest();
//	}
//
//	if (isFesto2) {
//		ExternalEventInTest();
//	}
//
//	Dispatcher dispatcher;
//	InterruptDecoder Decoder;
//
//	ThreadCtl( _NTO_TCTL_IO, 0);
//	//DecoderTest();
//	//DispatcherTest();
//
//	g_actors = new Actors();
//
//	Actors actors;
//	//HeightSensor heightSensor;
//
//	Sensors sensors;
//	if (!sensors.initSensors()) {
//		std::cout << "[Main] Sensor init failed!" << std::endl;
//		return -1;
//	}
//
//	std::cout << "[Main] Sensors and actors initialized!" << std::endl;
//
//	std::cout << "hi" << std::endl;
//
//	//return 0;
//
//	bool isPusher = pusherTest(&sensors, &actors);
//	bool drive = false;
//
////	struct PartPacket {
////		uint8_t type 	: 4;
////		bool isBad 		: 1;
////		uint16_t 	 	: 11;	// fill to 16 bit
////		uint16_t id;
////	};
////
////	std::cout << sizeof(PartPacket) << std::endl;
//
//	//heightSensor.startMeasurement();
//
//	while (true) {
//		// read
//		sensors.update();
//
//		// calculate
//		clock_t timestamp = std::clock();
//		clock_t timestampSec = timestamp / (CLOCKS_PER_SEC / 10);
//
//		//std::cout << "[Main] Hoehe: " << heightSensor.getHeight() << std::endl;
//
//		if (!drive) {
//			actors.lightGreenOn();
//			actors.lightYellowOff();
//		}
//		else {
//			if (timestampSec % 2 == 0) {
//				actors.lightYellowOn();
//			}
//			else {
//				actors.lightYellowOff();
//			}
//		}
//
//		if (sensors.getLs1()) {
//			drive = true;
//		}
//
//		if (sensors.getLs3()) {
//			drive = false;
//		}
//
//		if (!isPusher && sensors.getLs2()) {
//			actors.activateJunction();
//		}
//
//		if (drive) {
//			actors.driveForward();
//			actors.lightGreenOff();
//		}
//		else {
//			actors.driveStop();
//			actors.deactivateJunction();
//			actors.lightYellowOff();
//		}
//
//		// write
//		actors.update();
//	}
//
//	//heightSensor.stopMeasurement();
//
//	return 0;
//}
