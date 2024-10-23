/*
 * Sensors.cpp
 *
 *  Created on: 23.10.2024
 *      Author: Philipp
 */

#include "Sensors.h"

Sensors::Sensors() {
}

bool Sensors::initSensors(){
	uintptr_t gpio_bank_0 = mmap_device_io(0x1000, (uint64_t) GPIO_BANK_0);

	return (gpio_bank_0 != MAP_DEVICE_FAILED);
}




Sensors::~Sensors() {
}

