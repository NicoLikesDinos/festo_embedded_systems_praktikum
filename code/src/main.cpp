#include <iostream>
#include <stdint.h>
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
#include "Client.h"

bool pusherTest(Sensors* sensors, Actors* actors) {
	actors->deactivateJunction();
	actors->update();
	sensors->update();
	return sensors->getMetalDetectJunction();
}

class TestClient : Client {
public:
	void sendTestEvent() {
		std::cout << "[TestClient] Sende Event " << _PULSE_CODE_MINAVAIL + 3 << " mit Wert " << 187 << " an den Dispatcher" << std::endl;
		sendEvent(_PULSE_CODE_MINAVAIL + 3, 187);

		std::cout << "[TestClient] Sende Event " << _PULSE_CODE_MINAVAIL + 4 << " mit Wert 0x" << std::hex << 0xAFFE << " an den Dispatcher" << std::endl;
		sendEvent(_PULSE_CODE_MINAVAIL + 4, 0xAFFE);
	}

	void handleEvents() {
		std::cout << "[TestClient] Subscribe auf event " << _PULSE_CODE_MINAVAIL + 3 << std::endl;
		subscribe(_PULSE_CODE_MINAVAIL + 3);

		std::cout << "[TestClient] Subscribe auf event " << _PULSE_CODE_MINAVAIL + 4 << std::endl;
		subscribe(_PULSE_CODE_MINAVAIL + 4);

		std::cout << "[TestClient] Starte mit listen..." << std::endl;

		// kleine schleife, weil wir zwei test events schicken
		for (int i = 0; i < 2; i++)
		{
			Event event = listen();

			std::cout << "[TestClient] Event recieved" << std::endl;

			switch (event.type)
			{
			case _PULSE_CODE_MINAVAIL + 3:
				std::cout << "[TestClient] Handle event. Type " << event.type << std::endl;
				break;
			case _PULSE_CODE_MINAVAIL + 4:
				std::cout << "[TestClient] Handle different event. Type " << event.type << " value 0x" << std::hex << event.value << std::endl;
			}
		}

		std::cout << "[TestClient] Unsubscribe von event " << _PULSE_CODE_MINAVAIL + 3 << std::endl;
		unsubscribe(_PULSE_CODE_MINAVAIL + 3);

		std::cout << "[TestClient] Unsubscribe von event " << _PULSE_CODE_MINAVAIL + 4 << std::endl;
		unsubscribe(_PULSE_CODE_MINAVAIL + 4);
	}

	void interruptTest() {
		for (int i = 1; i < 11; i++) {
			subscribe(_PULSE_CODE_MINAVAIL + i);
		}

		while (true) {
			Event event = listen();
			std::cout << "[TestClient] Event recieved " << event.type << " value " << event.value << std::endl;
		}
	}
};

void DispatcherTest() {
	std::cout << "== Dispatcher Test ==" << std::endl;

	Dispatcher dispatcher;

	sleep(1);

	TestClient client1;
	std::thread clientThread = std::thread(&TestClient::handleEvents, &client1);

	sleep(1);

	TestClient client2;
	client2.sendTestEvent();

	clientThread.join();

	std::cout << "== Dispatcher Test Ende ==" << std::endl;
	return;
}

void DecoderTest() {
	Dispatcher dispatcher;
	InterruptDecoder *Decoder;
	Decoder = new InterruptDecoder;
	Decoder->initInerruptDecoder();
	Decoder->runInterruptDecoder();

	TestClient client;
	std::thread(&TestClient::interruptTest, &client).detach();

	std::cout << "[DecoderTest] Decoder and TestClient running\n" << std::endl;

	sleep(100);

	delete Decoder;
}

int main(int argc, char** args) {
	::testing::InitGoogleTest(&argc, args);
	if (RUN_ALL_TESTS() < 0) {
		std::cout << "[Main] Tests failed!" << std::endl;
	}

	std::cout << "[Main] Hello World!!!" << std::endl;

	ThreadCtl( _NTO_TCTL_IO, 0);

	Actors actors;

	Sensors sensors;
	if (!sensors.initSensors()) {
		std::cout << "[Main] Sensor init failed!" << std::endl;
		return -1;
	}

	HeightSensor heightSensor;
	if (!heightSensor.init()) {
		std::cout << "[Main] HeightSensor init failed!" << std::endl;
		return -1;
	}

	std::cout << "[Main] Sensors and actors initialized!" << std::endl;

	//DispatcherTest();

	DecoderTest();

	bool isPusher = pusherTest(&sensors, &actors);

	bool drive = false;

//	struct PartPacket {
//		uint8_t type 	: 4;
//		bool isBad 		: 1;
//		uint16_t 	 	: 11;	// fill to 16 bit
//		uint16_t id;
//	};
//
//	std::cout << sizeof(PartPacket) << std::endl;

	heightSensor.startMeasurement();

	while (true) {
		// read
		sensors.update();

		// calculate
		clock_t timestamp = std::clock();
		clock_t timestampSec = timestamp / (CLOCKS_PER_SEC / 10);

		std::cout << "[Main] Hoehe: " << heightSensor.getHeight() << std::endl;

		if (!drive) {
			actors.lightGreenOn();
			actors.lightYellowOff();
		}
		else {
			if (timestampSec % 2 == 0) {
				actors.lightYellowOn();
			}
			else {
				actors.lightYellowOff();
			}
		}

		if (sensors.getLs1()) {
			drive = true;
		}

		if (sensors.getLs3()) {
			drive = false;
		}

		if (!isPusher && sensors.getLs2()) {
			actors.activateJunction();
		}

		if (drive) {
			actors.driveForward();
			actors.lightGreenOff();
		}
		else {
			actors.driveStop();
			actors.deactivateJunction();
			actors.lightYellowOff();
		}

		// write
		actors.update();
	}

	heightSensor.stopMeasurement();

	return 0;
}
