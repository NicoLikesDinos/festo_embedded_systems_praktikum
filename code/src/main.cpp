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

	std::cout << "Actors initialized!" << std::endl;

	Sensors sensors;
	if (!sensors.initSensors()) {
		std::cout << "Sensor init failed!" << std::endl;
		return -1;
	}

	std::cout << "Sensors initialized!" << std::endl;

	bool drive = false;

	while (true) {
		// read
		sensors.update();

		// calculate
		clock_t timestamp = std::clock();
		clock_t timestampSec = timestamp / (CLOCKS_PER_SEC / 10);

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

		if (sensors.getLs2()) {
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

	return 0;
}
