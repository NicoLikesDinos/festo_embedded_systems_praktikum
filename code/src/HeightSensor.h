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
#include "DispatcherClient.h"
#include "Timer.h"

class ADC;
class TSCADC;

class HeightSensor : public DispatcherClient {
public:
	HeightSensor();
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
	int m_beltMeasurementCount;
	bool m_shouldSend;
	bool m_rawMode;

	std::thread m_receivingThread;
	std::ofstream m_logFile;
	TSCADC* m_tsc;
	ADC* m_adc;
	Timer m_timer;
};

#endif /* SRC_HEIGHTSENSOR_H_ */
