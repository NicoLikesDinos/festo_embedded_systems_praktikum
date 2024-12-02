/*
 * HeightSensor.cpp
 *
 *  Created on: 30.10.2024
 *      Author: Nico
 */

#include "HeightSensor.h"
#include "util.h"
#include "Events.h"

#include <iostream>
#include <chrono>
#include <ctime>
#include <sstream>
#include <sys/mman.h>
#include <sys/stat.h>
#include <hw/inout.h>
#include <sys/neutrino.h>
#include <sys/procmgr.h>

#include "adc/ADC.h"
#include "adc/TSCADC.h"

#define BIT_MASK(x) (0x1 << (x))

#define ADC_BASE 0x44E0D000

#define PULSE_STOP_THREAD _PULSE_CODE_MINAVAIL + 1
#define PULSE_ADC_SAMLING_DONE _PULSE_CODE_MINAVAIL + 2

#define LOG_FOLDER_NAME "ESEP-Team-1-1"
#define LOG_FILE_NAME "Height_Log_"

HeightSensor::HeightSensor()
: m_height(0), m_shouldSend(0), m_beltMeasurementCount(0)
{
	m_chanID = ChannelCreate(0); // Create channel to receive interrupt pulse messages.
	if (m_chanID < 0)
	{
		perror("[HeightSensor] Could not create a channel!\n");
		exit(EXIT_FAILURE);
	}

	m_conID = ConnectAttach(0, 0, m_chanID, _NTO_SIDE_CHANNEL, 0); // Connect to channel.
	if (m_conID < 0)
	{
		perror("[HeightSensor] Could not connect to channel!");
		exit(EXIT_FAILURE);
	}

	createLogFile();

	m_tsc = new TSCADC();
	m_adc = new ADC(*m_tsc);
}

HeightSensor::~HeightSensor() {
	int detach_status = ConnectDetach(m_conID);
	if (detach_status != EOK)
	{
		perror("[HeightSensor] Detaching channel failed!");
		exit(EXIT_FAILURE);
	}

	int destroy_status = ChannelDestroy(m_chanID);
	if (destroy_status != EOK)
	{
		perror("[HeightSensor] Destroying channel failed!");
		exit(EXIT_FAILURE);
	}

	if (m_logFile.is_open()) {
		m_logFile.close();
	}

	delete m_tsc;
	delete m_adc;
}

void HeightSensor::createLogFile() {
	//ThreadCtl(_NTO_TCTL_IO, 0);

	mkdir(LOG_FOLDER_NAME, 0777);

	std::time_t now = std::time(nullptr);
	std::tm* localTime = std::localtime(&now);

	std::ostringstream filePath;
	filePath << LOG_FOLDER_NAME << "/" << LOG_FILE_NAME
			<< localTime->tm_mday << "."
			<< (1 + localTime->tm_mon) << "."
			<< (1900 + localTime->tm_year) << "_"
			<< localTime->tm_hour << ":"
			<< localTime->tm_min << ":"
			<< localTime->tm_sec << ".csv";

	m_logFile.open(filePath.str());
}

void HeightSensor::receivingRoutine(int channelID, ADC* adc)
{
	ThreadCtl(_NTO_TCTL_IO, 0); // Request IO privileges for this thread.

	_pulse msg;
	bool receivingRunning = true;

	printf("[HeightSensor] Message thread started.\n");

	while (receivingRunning)
	{
		int recvid = MsgReceivePulse(channelID, &msg, sizeof(_pulse), nullptr);

		if (recvid < 0)
		{
			perror("[HeightSensor] MsgReceivePulse failed!");
			return;
		}

		if (recvid == 0)
		{ // pulse received.

			// Stop thread while it blocks.
			if (msg.code == PULSE_STOP_THREAD)
			{
				printf("[HeightSensor] Thread kill code received!\n");
				receivingRunning = false;
				continue;
			}

			// ADC interrupt value.
			if (msg.code == PULSE_ADC_SAMLING_DONE)
			{
				printf("[HeightSensor] Value from adc with value %d!\n", msg.value);
				setHeight(msg.value.sival_int);
				//if (messuring)
				adc->sample();
			}

			// Do not ignore OS pulses!
		}
	}

	printf("[HeightSensor] Message thread stops...\n");
}

void HeightSensor::startMeasurement() {
	m_adc->registerAdcISR(m_conID, PULSE_ADC_SAMLING_DONE);
	m_receivingThread = std::thread(&HeightSensor::receivingRoutine, this, m_chanID, m_adc);

	m_adc->sample();
}

void HeightSensor::stopMeasurement() {
	m_adc->adcDisable();
	m_adc->unregisterAdcISR();

	MsgSendPulse(m_conID, -1, PULSE_STOP_THREAD, 0);
	m_receivingThread.join();
}

int HeightSensor::getHeight() {
	return m_height;
}

void HeightSensor::setHeight(int digitalValue) {
	m_height = digitalValue;

	if (m_logFile.is_open()) {
		m_logFile << digitalValue << ",";
	}

	// wenn der gemessende wert nicht der bandhöhe entspricht
	if (!isInToleranceRel<int>(m_height, 3650, 0.1f, 0.1f)) {
		// dann setze shouldSent auf true
		m_shouldSend = true;
	}
	// sonst wenn vorher gesendet wurde
	else if (m_shouldSend) {
		// dann zähle wie oft der band wert gesendet wird
		m_beltMeasurementCount++;
		// und gucke dass nicht mehr als drei band werte gesendet werden
		if (m_beltMeasurementCount > 3) {
			m_shouldSend = false;
		}
	}

	if (m_shouldSend) {
		sendEvent(HS_SAMPLE, m_height);
	}
}
