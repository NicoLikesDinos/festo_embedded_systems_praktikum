/*
 * Actors.cpp
 *
 *  Created on: 23.10.2024
 *      Author: Nico
 */

#include "Actors.h"
#include "FestoDefines.h"
#include "util.h"

#include <iostream>
#include <sys/mman.h>
#include <hw/inout.h>
#include <sys/neutrino.h>


Actors* g_actors;

Actors::Actors() :
m_setSnapshotGPIO1 (0),	m_setSnapshotGPIO2 (0), m_clearSnapshotGPIO1 (0), m_clearSnapshotGPIO2 (0)
{
	m_mappedGPIO1 = mmap_device_io(MAP_IO_SIZE, GPIO_PORT_1);
	if (MAP_DEVICE_FAILED == m_mappedGPIO1) {
		perror("[Actors] MAP_DEVICE_FAILED");
		exit(EXIT_FAILURE);
	}

	m_mappedGPIO2 = mmap_device_io(MAP_IO_SIZE, GPIO_PORT_2);
	if (MAP_DEVICE_FAILED == m_mappedGPIO2) {
		perror("[Actors] MAP_DEVICE_FAILED");
		exit(EXIT_FAILURE);
	}

	out32((uintptr_t) (m_mappedGPIO2 + GPIO_OE), 0x0); /* gpio_bank_2 ist beim Start des Systems noch nicht auf output eingestellt */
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

	update();
}

void Actors::setBitGPIO2(char bit) {
	m_setSnapshotGPIO2 |= 1 << bit;
	m_clearSnapshotGPIO2 &= ~(1 << bit);

	update();
}

void Actors::clearBitGPIO1(char bit) {
	m_clearSnapshotGPIO1 |= 1 << bit;
	m_setSnapshotGPIO1 &= ~(1 << bit);

	update();
}

void Actors::clearBitGPIO2(char bit) {
	m_clearSnapshotGPIO2 |= 1 << bit;
	m_setSnapshotGPIO2 &= ~(1 << bit);

	update();
}

void Actors::lightRedOn() {
	std::lock_guard<std::mutex> lock(m_mutex);

//	auto duration = std::chrono::system_clock::now().time_since_epoch();
//	auto millis = std::chrono::duration_cast<std::chrono::milliseconds>(duration).count();
//	LOG("[Actors] RedLightOn Timestamp" << millis);

	setBitGPIO1(GPIO1_LIGHT_RED);
}

void Actors::lightYellowOn() {
	std::lock_guard<std::mutex> lock(m_mutex);
	setBitGPIO1(GPIO1_LIGHT_YELLOW);
}

void Actors::lightGreenOn() {
	std::lock_guard<std::mutex> lock(m_mutex);
	setBitGPIO1(GPIO1_LIGHT_GREEN);
}

void Actors::lightRedOff() {
	std::lock_guard<std::mutex> lock(m_mutex);
	clearBitGPIO1(GPIO1_LIGHT_RED);
}

void Actors::lightYellowOff() {
	std::lock_guard<std::mutex> lock(m_mutex);
	clearBitGPIO1(GPIO1_LIGHT_YELLOW);
}

void Actors::lightGreenOff() {
	std::lock_guard<std::mutex> lock(m_mutex);
	clearBitGPIO1(GPIO1_LIGHT_GREEN);
}

void Actors::lampStartOn() {
	std::lock_guard<std::mutex> lock(m_mutex);
	setBitGPIO2(GPIO2_LAMP_START);
}

void Actors::lampResetOn() {
	std::lock_guard<std::mutex> lock(m_mutex);
	setBitGPIO2(GPIO2_LAMP_RESET);
}

void Actors::lampQ1On() {
	std::lock_guard<std::mutex> lock(m_mutex);
	setBitGPIO2(GPIO2_LAMP_Q1);
}

void Actors::lampQ2On() {
	std::lock_guard<std::mutex> lock(m_mutex);
	setBitGPIO2(GPIO2_LAMP_Q2);
}

void Actors::lampStartOff() {
	std::lock_guard<std::mutex> lock(m_mutex);
	clearBitGPIO2(GPIO2_LAMP_START);
}

void Actors::lampResetOff() {
	std::lock_guard<std::mutex> lock(m_mutex);
	clearBitGPIO2(GPIO2_LAMP_RESET);
}

void Actors::lampQ1Off() {
	std::lock_guard<std::mutex> lock(m_mutex);
	clearBitGPIO2(GPIO2_LAMP_Q1);
}

void Actors::lampQ2Off() {
	std::lock_guard<std::mutex> lock(m_mutex);
	clearBitGPIO2(GPIO2_LAMP_Q2);
}


void Actors::activateJunction() {
	std::lock_guard<std::mutex> lock(m_mutex);
	setBitGPIO1(GPIO1_JUNCTION);
}

void Actors::deactivateJunction() {
	std::lock_guard<std::mutex> lock(m_mutex);
	clearBitGPIO1(GPIO1_JUNCTION);
}

void Actors::driveForward() {
	std::lock_guard<std::mutex> lock(m_mutex);
	clearBitGPIO1(GPIO1_DRIVE_SLOW);
	clearBitGPIO1(GPIO1_DRIVE_STOP);
	clearBitGPIO1(GPIO1_DRIVE_BACKWARD);

	setBitGPIO1(GPIO1_DRIVE_FORWARD);
}

void Actors::driveBackward() {
	std::lock_guard<std::mutex> lock(m_mutex);
	clearBitGPIO1(GPIO1_DRIVE_SLOW);
	clearBitGPIO1(GPIO1_DRIVE_STOP);
	clearBitGPIO1(GPIO1_DRIVE_FORWARD);

	setBitGPIO1(GPIO1_DRIVE_BACKWARD);
}

void Actors::driveForwardSlow() {
	driveForward();
	setBitGPIO1(GPIO1_DRIVE_SLOW);
}

void Actors::driveBackwardSlow() {
	driveBackward();
	setBitGPIO1(GPIO1_DRIVE_SLOW);
}

void Actors::driveStop() {
	std::lock_guard<std::mutex> lock(m_mutex);
	clearBitGPIO1(GPIO1_DRIVE_SLOW);
	clearBitGPIO1(GPIO1_DRIVE_BACKWARD);
	clearBitGPIO1(GPIO1_DRIVE_FORWARD);

	setBitGPIO1(GPIO1_DRIVE_STOP);
}
