/*
 * Sensors.cpp
 *
 *  Created on: 23.10.2024
 *      Author: Philipp
 */

#include "Sensors.h"

#include <sys/mman.h>
#include <hw/inout.h>
#include <sys/neutrino.h>

Sensors::Sensors() {
}

Sensors::~Sensors() {
}

bool Sensors::initSensors(){
	m_mappedGPIO0 = mmap_device_io(0x1000, (uint64_t) GPIO_BANK_0);

	return (m_mappedGPIO0 != MAP_DEVICE_FAILED);
}

void Sensors::update() {
	m_snapshotGPIO0 = in32(m_mappedGPIO0 + GPIO_IN);
}

bool Sensors::getLs1() {
	return !isBitSetGPIO0(LS_1);
}

bool Sensors::getLs2() {
	return !isBitSetGPIO0(LS_2);
}

bool Sensors::getLs3() {
	return !isBitSetGPIO0(LS_3);
}

bool Sensors::getLs4() {
	return !isBitSetGPIO0(LS_4);
}

bool Sensors::isBitSetGPIO0(char bit) {
	return m_snapshotGPIO0 & (1 << bit);
}
