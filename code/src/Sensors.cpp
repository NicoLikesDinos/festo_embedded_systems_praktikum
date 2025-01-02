/*
 * Sensors.cpp
 *
 *  Created on: 23.10.2024
 *      Author: Philipp
 */

#include "Sensors.h"

#include <hw/inout.h>
#include <sys/mman.h>
#include <sys/procmgr.h>

Sensors::Sensors() :
m_mappedGPIO0 (0), m_snapshotGPIO0(0){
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

uint32_t Sensors::getRawRegister() {
	return m_snapshotGPIO0;
}

bool Sensors::getLs1() {
	return !isBitSetGPIO0(GPIO0_LB_1);
}

bool Sensors::getLs2() {
	return !isBitSetGPIO0(GPIO0_LB_2);
}

bool Sensors::getLs3() {
	return !isBitSetGPIO0(GPIO0_LB_3);
}

bool Sensors::getLs4() {
	return !isBitSetGPIO0(GPIO0_LB_4);
}

bool Sensors::getMetalDetectJunction(){
	return isBitSetGPIO0(GPIO0_METAL_DETECTOR_JUNCTION);
}

bool Sensors::getMetalDetect(){
	return isBitSetGPIO0(GPIO0_METAL_DETECTOR);
}

bool Sensors::getButtonStart(){
	return isBitSetGPIO0(GPIO0_BUTTON_START);
}

bool Sensors::getButtonStop(){
	return !isBitSetGPIO0(GPIO0_BUTTON_STOP);
}

bool Sensors::getButtonReset(){
	return isBitSetGPIO0(GPIO0_BUTTON_RESET);
}

bool Sensors::getEmergency(){
	return !isBitSetGPIO0(GPIO0_BUTTON_EMERGENCY);
}


bool Sensors::isBitSetGPIO0(char bit) {
	return m_snapshotGPIO0 & (1 << bit);
}
