/*
 * HeightSensor.h
 *
 *  Created on: 30.10.2024
 *      Author: Nico
 */

#ifndef SRC_HEIGHTSENSOR_H_
#define SRC_HEIGHTSENSOR_H_

#include <thread>
#include <fstream>
#include <deque>
#include <vector>
#include "DispatcherClient.h"
#include "Timer.h"

class ADC;
class TSCADC;
class MotorContext;

class HeightSensor : public DispatcherClient {
public:
	HeightSensor(MotorContext* motorContext);
	virtual ~HeightSensor();

	bool init();
	void startMeasurement();
	void stopMeasurement();

	int getHeight();

	std::ofstream* getLogFile();

private:
	void receivingRoutine();
	void createLogFile();
	void sendHeight(int digitalValue);

	int m_height;
	int m_beltHeightMeasurementCount;
	uint32_t m_previousBeltCount;
	bool m_shouldSend;
	bool m_rawMode;
	std::deque<int> m_filterFifo;
	std::vector<int> toFindMedian;

	MotorContext* m_motorContext;
	std::thread m_receivingThread;
	std::ofstream m_logFile;
	TSCADC* m_tsc;
	ADC* m_adc;
	Timer m_timer;
};

#endif /* SRC_HEIGHTSENSOR_H_ */
