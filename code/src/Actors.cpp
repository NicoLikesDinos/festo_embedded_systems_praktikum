/*
 * Actors.cpp
 *
 *  Created on: 23.10.2024
 *      Author: Nico
 */

#include "Actors.h"

#include <iostream>
#include <sys/mman.h>
#include <hw/inout.h>
#include <sys/neutrino.h>

#define MAP_IO_SIZE 0x1000

#define GPIO_BANK_1 0x4804C000
#define GPIO_BANK_2 0x481AC000

#define GPIO_CLEAR 0x190
#define GPIO_SET 0x194

#define LIGHT_RED 16
#define LIGHT_YELLOW 17
#define LIGHT_GREEN 18

#define LAMP_START 2
#define LAMP_RESET 3
#define LAMP_Q1 4
#define LAMP_Q2 5

#define JUNCTION 19

#define DRIVE_FORWARD 12
#define DRIVE_BACKWARD 13
#define DRIVE_SLOW 14
#define DRIVE_STOP 15

Actors::Actors() :
m_setSnapshotGPIO1 (0),	m_setSnapshotGPIO2 (0), m_clearSnapshotGPIO1 (0), m_clearSnapshotGPIO2 (0)
{
	m_mappedGPIO1 = mmap_device_io(MAP_IO_SIZE, GPIO_BANK_1);
	if (MAP_DEVICE_FAILED == m_mappedGPIO1) {
		perror("[Actors] MAP_DEVICE_FAILED");
		exit(EXIT_FAILURE);
	}

	m_mappedGPIO2 = mmap_device_io(MAP_IO_SIZE, GPIO_BANK_2);
	if (MAP_DEVICE_FAILED == m_mappedGPIO2) {
		perror("[Actors] MAP_DEVICE_FAILED");
		exit(EXIT_FAILURE);
	}
}

Actors::~Actors() {
	if ((int)MAP_DEVICE_FAILED == munmap_device_io(m_mappedGPIO1, MAP_IO_SIZE)) {
		perror("[Actors] UNMAP_DEVICE_FAILED");
		exit(EXIT_FAILURE);
	}

	if ((int)MAP_DEVICE_FAILED == munmap_device_io(m_mappedGPIO2, MAP_IO_SIZE)) {
		perror("[Actors] UNMAP_DEVICE_FAILED");
		exit(EXIT_FAILURE);
	}
}

void Actors::update() {
	out32(m_mappedGPIO1 + GPIO_SET, m_setSnapshotGPIO1);
	out32(m_mappedGPIO2 + GPIO_SET, m_setSnapshotGPIO2);

	out32(m_mappedGPIO1 + GPIO_CLEAR, m_clearSnapshotGPIO1);
	out32(m_mappedGPIO2 + GPIO_CLEAR, m_clearSnapshotGPIO2);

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

void Actors::lampStartOn() {
	setBitGPIO2(LAMP_START);
}

void Actors::lampResetOn() {
	setBitGPIO2(LAMP_RESET);
}

void Actors::lampQ1On() {
	setBitGPIO2(LAMP_Q1);
}

void Actors::lampQ2On() {
	setBitGPIO2(LAMP_Q2);
}

void Actors::lampStartOff() {
	clearBitGPIO2(LAMP_START);
}

void Actors::lampResetOff() {
	clearBitGPIO2(LAMP_RESET);
}

void Actors::lampQ1Off() {
	clearBitGPIO2(LAMP_Q1);
}

void Actors::lampQ2Off() {
	clearBitGPIO2(LAMP_Q2);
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
