#include <iostream>
#include <stdint.h>
#include <sys/mman.h>
#include <hw/inout.h>
#include <sys/neutrino.h>

#include "Actors.h"
#include "Sensors.h"
#include "InterruptDecoder.h"
#include "HeightSensor.h"

bool pusherTest(Sensors* sensors, Actors* actors) {
	actors->deactivateJunction();
	actors->update();
	sensors->update();
	return sensors->getMetalDetectJunction();
}

#include <sys/dispatch.h>

int main() {
#ifdef TEST
	std::cout << "Hello World!!!" << std::endl;
#endif

	name_attach(NULL, ATTACH_POINT, NAME_FLAG_ATTACH_GLOBAL);
	ThreadCtl( _NTO_TCTL_IO, 0);

	Actors actors;
	if (!actors.init()) {
		std::cout << "Actor init failed!" << std::endl;
		return -1;
	}

	std::cout << "Actors initialized!" << std::endl;

	Sensors sensors;
	if (!sensors.initSensors()) {
		std::cout << "Sensor init failed!" << std::endl;
		return -1;
	}

	HeightSensor heightSensor;
	if (!heightSensor.init()) {
		std::cout << "HeightSensor init failed!" << std::endl;
		return -1;
	}

	std::cout << "Sensors initialized!" << std::endl;

	InterruptDecoder *Decoder;
	Decoder = new InterruptDecoder;
	Decoder->initInerruptDecoder();
	Decoder->runInterruptDecoder();

	std::cout << "Decoder da\n" << std::endl;

	sleep(100);

	delete Decoder;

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

		std::cout << "Hoehe: " << heightSensor.getHeight() << std::endl;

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
