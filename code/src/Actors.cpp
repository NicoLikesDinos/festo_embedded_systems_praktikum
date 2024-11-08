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

#define MAP_IO_SIZE 0x1000

#define GPIO_PORT_1 0x4804C000
#define GPIO_PORT_2 0x481AC000

#define GPIO_CLEAR_REGISTER 0x190
#define GPIO_SET_REGISTER 0x194

#define LIGHT_RED_PIN 16
#define LIGHT_YELLOW_PIN 17
#define LIGHT_GREEN_PIN 18

#define LAMP_START_PIN 2
#define LAMP_RESET_PIN 3
#define LAMP_Q1_PIN 4
#define LAMP_Q2_PIN 5

#define JUNCTION_PIN 19

#define DRIVE_FORWARD_PIN 12
#define DRIVE_BACKWARD_PIN 13
#define DRIVE_SLOW_PIN 14
#define DRIVE_STOP_PIN 15

Actors::Actors() {
	m_setSnapshotGPIO1 = 0;
	m_setSnapshotGPIO2 = 0;
	m_clearSnapshotGPIO1 = 0;
	m_clearSnapshotGPIO2 = 0;
	m_mappedGPIO1 = 0;
	m_mappedGPIO2 = 0;
}

Actors::~Actors() {
	if (m_mappedGPIO1 && MAP_DEVICE_FAILED != m_mappedGPIO1) {
		munmap_device_io(m_mappedGPIO1, MAP_IO_SIZE);
	}

	if (m_mappedGPIO2 && MAP_DEVICE_FAILED != m_mappedGPIO2) {
		munmap_device_io(m_mappedGPIO2, MAP_IO_SIZE);
	}
}

bool Actors::init() {
	m_mappedGPIO1 = mmap_device_io(MAP_IO_SIZE, GPIO_PORT_1);
	if (MAP_DEVICE_FAILED == m_mappedGPIO1) {
		return false;
	}

	m_mappedGPIO2 = mmap_device_io(MAP_IO_SIZE, GPIO_PORT_2);
	if (MAP_DEVICE_FAILED == m_mappedGPIO2) {
		return false;
	}

	return true;
}

void Actors::update() {
	out32(m_mappedGPIO1 + GPIO_SET_REGISTER, m_setSnapshotGPIO1);
	out32(m_mappedGPIO2 + GPIO_SET_REGISTER, m_setSnapshotGPIO2);

	out32(m_mappedGPIO1 + GPIO_CLEAR_REGISTER, m_clearSnapshotGPIO1);
	out32(m_mappedGPIO2 + GPIO_CLEAR_REGISTER, m_clearSnapshotGPIO2);

	m_setSnapshotGPIO1 = 0;
	m_setSnapshotGPIO2 = 0;
	m_clearSnapshotGPIO1 = 0;
	m_clearSnapshotGPIO2 = 0;
}

void Actors::setBitGPIO1(char bit) {
	m_setSnapshotGPIO1 |= 1 << bit;
	m_clearSnapshotGPIO1 &= ~(1 << bit);
}

void Actors::setBitGPIO2(char bit) {
	m_setSnapshotGPIO2 |= 1 << bit;
	m_clearSnapshotGPIO2 &= ~(1 << bit);
}

void Actors::clearBitGPIO1(char bit) {
	m_clearSnapshotGPIO1 |= 1 << bit;
	m_setSnapshotGPIO1 &= ~(1 << bit);
}

void Actors::clearBitGPIO2(char bit) {
	m_clearSnapshotGPIO2 |= 1 << bit;
	m_setSnapshotGPIO2 &= ~(1 << bit);
}

void Actors::lightRedOn() {
	setBitGPIO1(LIGHT_RED_PIN);
}

void Actors::lightYellowOn() {
	setBitGPIO1(LIGHT_YELLOW_PIN);
}

void Actors::lightGreenOn() {
	setBitGPIO1(LIGHT_GREEN_PIN);
}

void Actors::lightRedOff() {
	clearBitGPIO1(LIGHT_RED_PIN);
}

void Actors::lightYellowOff() {
	clearBitGPIO1(LIGHT_YELLOW_PIN);
}

void Actors::lightGreenOff() {
	clearBitGPIO1(LIGHT_GREEN_PIN);
}

void Actors::lampStartOn() {
	setBitGPIO2(LAMP_START_PIN);
}

void Actors::lampResetOn() {
	setBitGPIO2(LAMP_RESET_PIN);
}

void Actors::lampQ1On() {
	setBitGPIO2(LAMP_Q1_PIN);
}

void Actors::lampQ2On() {
	setBitGPIO2(LAMP_Q2_PIN);
}

void Actors::lampStartOff() {
	clearBitGPIO2(LAMP_START_PIN);
}

void Actors::lampResetOff() {
	clearBitGPIO2(LAMP_RESET_PIN);
}

void Actors::lampQ1Off() {
	clearBitGPIO2(LAMP_Q1_PIN);
}

void Actors::lampQ2Off() {
	clearBitGPIO2(LAMP_Q2_PIN);
}

void Actors::activateJunction() {
	setBitGPIO1(JUNCTION_PIN);
}

void Actors::deactivateJunction() {
	clearBitGPIO1(JUNCTION_PIN);
}

void Actors::driveForward() {
	clearBitGPIO1(DRIVE_SLOW_PIN);
	clearBitGPIO1(DRIVE_STOP_PIN);
	clearBitGPIO1(DRIVE_BACKWARD_PIN);

	setBitGPIO1(DRIVE_FORWARD_PIN);
}

void Actors::driveBackward() {
	clearBitGPIO1(DRIVE_SLOW_PIN);
	clearBitGPIO1(DRIVE_STOP_PIN);
	clearBitGPIO1(DRIVE_FORWARD_PIN);

	setBitGPIO1(DRIVE_BACKWARD_PIN);
}

void Actors::driveForwardSlow() {
	driveForward();
	setBitGPIO1(DRIVE_SLOW_PIN);
}

void Actors::driveBackwardSlow() {
	driveBackward();
	setBitGPIO1(DRIVE_SLOW_PIN);
}

void Actors::driveStop() {
	clearBitGPIO1(DRIVE_SLOW_PIN);
	clearBitGPIO1(DRIVE_BACKWARD_PIN);
	clearBitGPIO1(DRIVE_FORWARD_PIN);

	setBitGPIO1(DRIVE_STOP_PIN);
}
