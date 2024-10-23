#include <iostream>
#include <sys/mman.h>
#include <hw/inout.h>
#include <sys/neutrino.h>

#include "Actors.h"
#include "Sensors.h"

int main() {
	std::cout << "Hello World!!!" << std::endl;

	ThreadCtl( _NTO_TCTL_IO, 0);

	Actors actors;
	if (!actors.init()) {
		std::cout << "Actor init failed!" << std::endl;
		return -1;
	}

	Sensors sensors;
	if (!sensors.initSensors()) {
		std::cout << "Sensor init failed!" << std::endl;
		return -1;
	}

	bool drive = false;

	while (true) {
		// read
		sensors.update();

		// calculate
		clock_t timestamp = std::clock();
		clock_t timestampSec = timestamp / (CLOCKS_PER_SEC / 10);

		if (!drive) {
			std::cout << "Turning light on!" << std::endl;
			actors.lightGreenOn();
			actors.lightYellowOff();
		}
		else {
			if (timestampSec % 2 == 0) {
				std::cout << "Turning light on!" << std::endl;
				actors.lightYellowOn();
			}
			else {
				actors.lightYellowOff();
			}
		}

		if (sensors.getLs1()) {
			std::cout << "Start barrier broken!" << std::endl;
			drive = true;
		}

		if (sensors.getLs3()) {
			std::cout << "End barrier broken!" << std::endl;
			drive = false;
		}

		if (sensors.getLs2()) {
			actors.activateJunction();
		}

		if (drive) {
			std::cout << "Drive forward!" << std::endl;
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

	return 0;
}
