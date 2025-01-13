/*
 * HeightSensor.cpp
 *
 *  Created on: 30.10.2024
 *      Author: Nico
 */

#include "HeightSensor.h"
#include "Events.h"
#include "FestoDefines.h"
#include "context/MotorContext.h"
#include "global.h"

#include <iostream>
#include <chrono>
#include <ctime>
#include <sstream>

#include <hw/inout.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/neutrino.h>
#include <sys/procmgr.h>

#include "adc/ADC.h"
#include "adc/TSCADC.h"
#include "util.h"

#define PULSE_ADC_SAMLING_DONE _PULSE_CODE_MINAVAIL + 2

#define LOG_FOLDER_NAME "ESEP-Team-1-1"
#define LOG_FILE_NAME "Height_Log_"

HeightSensor::HeightSensor(MotorContext* motorContext)
: m_height(0),
  m_beltHeightMeasurementCount(4),
  m_previousBeltCount (0),
  m_shouldSend(false),
  m_rawMode(false),
  m_motorContext(motorContext)

{
	createLogFile();

	m_tsc = new TSCADC();
	m_adc = new ADC(*m_tsc);

	m_filterFifo.push_front(3600);
	m_filterFifo.push_front(3600);
	m_filterFifo.push_front(3600);



	startMeasurement();
}

HeightSensor::~HeightSensor() {
	if (m_logFile.is_open()) {
		m_logFile.close();
	}


	delete m_tsc;
	delete m_adc;
}

void HeightSensor::createLogFile() {
	//ThreadCtl(_NTO_TCTL_IO, 0);

	mkdir(LOG_FOLDER_NAME, 0777);

	//std::time_t now = std::time(nullptr);
	//std::tm* localTime = std::localtime(&now);

	static int count = 0;

	if (count == 7) count++;

	std::ostringstream filePath;
	filePath << LOG_FOLDER_NAME << "/" << LOG_FILE_NAME << count << ".csv";

	count++;

//	std::ostringstream filePath;
//	filePath << LOG_FOLDER_NAME << "/" << LOG_FILE_NAME
//			<< localTime->tm_mday << "."
//			<< (1 + localTime->tm_mon) << "."
//			<< (1900 + localTime->tm_year) << "_"
//			<< localTime->tm_hour << ":"
//			<< localTime->tm_min << ":"
//			<< localTime->tm_sec << ".csv";

	m_logFile.open(filePath.str());
}

void HeightSensor::receivingRoutine()
{
	ThreadCtl(_NTO_TCTL_IO, 0); // Request IO privileges for this thread.

	LOG("[HeightSensor] Message thread started.");

	bool measurementDone = false;
	subscribe(HS_RAW_DATA_MODE);

	while (true)
	{
		Event event = listen();

		if (event.type == KILL_THREAD) {
			return;
		}
		else if (event.type == HS_RAW_DATA_MODE) {
			m_rawMode = event.value;
			LOG("[HeightSensor] HS_RAW_DATA_MODE " << (int)event.value)
		}
		else if (event.type == PULSE_ADC_SAMLING_DONE && measurementDone == false) {
			//LOG("[HeightSensor] Value from adc with value!" << event.value);
			sendHeight(event.value);
			measurementDone = true;
		}
		else if (event.type == STD_TIMER_EXPIRED) {
			measurementDone = false;
			m_adc->sample();
		}
	}
}

void HeightSensor::startMeasurement() {
	m_adc->registerAdcISR(m_coid, PULSE_ADC_SAMLING_DONE);
	m_receivingThread = std::thread(&HeightSensor::receivingRoutine, this);
	m_timer.set(m_coid, 10, 10);
	//m_adc->sample();
}

void HeightSensor::stopMeasurement() {
	m_timer.stop();
	m_adc->adcDisable();
	m_adc->unregisterAdcISR();
	MsgSendPulse(m_coid, -1, KILL_THREAD, 0);
	m_receivingThread.join();
}

std::ofstream* HeightSensor::getLogFile() {
	return &m_logFile;
}

int HeightSensor::getHeight() {
	return m_height;
}

void HeightSensor::sendHeight(int digitalValue) {
	m_height = digitalValue;
	m_filterFifo.push_front(digitalValue);
	if(m_filterFifo.size() > 3){
		m_filterFifo.pop_back();
	}
	for(auto val : m_filterFifo){
		toFindMedian.push_back(val);
	}
	std::sort(toFindMedian.begin(), toFindMedian.end());
	m_height = toFindMedian[1];
	toFindMedian.clear();

	if (m_logFile.is_open()) {
		m_logFile << digitalValue << ",";
	}

	// wenn der gemessende wert nicht der bandhöhe entspricht
	if (!isInToleranceAbs<int>(m_height, g_calibrationValues.beltHeight, g_calibrationValues.digitPerMillimeter * 2, g_calibrationValues.digitPerMillimeter *2)) {
		// dann setze shouldSent auf true
		m_shouldSend = true;
		m_beltHeightMeasurementCount = 0;
	}
	else {
		// zähle wie oft der band wert gesendet wird
		m_beltHeightMeasurementCount++;
		if (m_beltHeightMeasurementCount > 10) {
			m_beltHeightMeasurementCount = 10;
		}
		m_shouldSend = false;
	}

	if ((m_shouldSend && m_previousBeltCount != m_motorContext->getBeltCount()) || m_beltHeightMeasurementCount == 3 || m_rawMode) {
		sendEvent(HS_SAMPLE, m_height);
	}

	m_previousBeltCount = m_motorContext->getBeltCount();
}
