/*
 * Actors.cpp
 *
 *  Created on: 23.10.2024
 *      Author: Nico
 */

#include "Actors.h"

#include <sys/mman.h>
#include <hw/inout.h>
#include <sys/neutrino.h>

Actors::Actors() {
	m_snapshotGPIO1 = 0;
	m_snapshotGPIO2 = 0;

}

Actors::~Actors() {
	// TODO Auto-generated destructor stub
}

bool Actors::init() {
	m_mappedGPIO1 = mmap_device_io(MAP_IO_SIZE, GPIO_BANK_1);
	if (MAP_DEVICE_FAILED == m_mappedGPIO1) {
		return false;
	}

	m_mappedGPIO2 = mmap_device_io(MAP_IO_SIZE, GPIO_BANK_2);
	if (MAP_DEVICE_FAILED == m_mappedGPIO2) {
		return false;
	}

	return true;
}

void Actors::update() {
	out32(m_mappedGPIO1 + GPIO_SET, m_snapshotGPIO1);
	out32(m_mappedGPIO2 + GPIO_SET, m_snapshotGPIO2);

	out32(m_mappedGPIO1 + GPIO_CLEAR, ~m_snapshotGPIO1);
	out32(m_mappedGPIO2 + GPIO_CLEAR, ~m_snapshotGPIO2);
}

void Actors::setBitGPIO1(char bit) {
	m_snapshotGPIO1 |= 1 << bit;
}

void Actors::setBitGPIO2(char bit) {
	m_snapshotGPIO2 |= 1 << bit;
}

void Actors::clearBitGPIO1(char bit) {
	m_snapshotGPIO1 &= ~(1 << bit);
}

void Actors::clearBitGPIO2(char bit) {
	m_snapshotGPIO2 &= ~(1 << bit);
}

void Actors::lightRedOn() {
	setBitGPIO1(LIGHT_RED);
}

void Actors::lightYellowOn() {
	setBitGPIO1(LIGHT_YELLOW);
}

void Actors::lightGreenOn() {
	setBitGPIO1(LIGHT_GREEN);
}

void Actors::lightRedOff() {
	clearBitGPIO1(LIGHT_RED);
}

void Actors::lightYellowOff() {
	clearBitGPIO1(LIGHT_YELLOW);
}

void Actors::lightGreenOff() {
	clearBitGPIO1(LIGHT_GREEN);
}

void Actors::activateJunction() {
	setBitGPIO1(JUNCTION);
}

void Actors::deactivateJunction() {
	clearBitGPIO1(JUNCTION);
}

void Actors::driveForward() {
	clearBitGPIO1(DRIVE_SLOW);
	clearBitGPIO1(DRIVE_STOP);
	clearBitGPIO1(DRIVE_BACKWARD);

	setBitGPIO1(DRIVE_FORWARD);
}

void Actors::driveBackward() {
	clearBitGPIO1(DRIVE_SLOW);
	clearBitGPIO1(DRIVE_STOP);
	clearBitGPIO1(DRIVE_FORWARD);

	setBitGPIO1(DRIVE_BACKWARD);
}

void Actors::driveForwardSlow() {
	driveForward();
	setBitGPIO1(DRIVE_SLOW);
}

void Actors::driveBackwardSlow() {
	driveBackward();
	setBitGPIO1(DRIVE_SLOW);
}

void Actors::driveStop() {
	clearBitGPIO1(DRIVE_SLOW);
	clearBitGPIO1(DRIVE_BACKWARD);
	clearBitGPIO1(DRIVE_FORWARD);

	setBitGPIO1(DRIVE_STOP);
}
