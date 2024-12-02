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

private:
	void receivingRoutine(int channelID, ADC *adc);
	void createLogFile();
	void setHeight(int digitalValue);

	int m_height;
	int m_shouldSend;
	int m_beltMeasurementCount;

	int m_chanID;
	int m_conID;
	std::thread m_receivingThread;
	std::ofstream m_logFile;
	TSCADC* m_tsc;
	ADC* m_adc;

	void receivingRoutine(int channelID, ADC *adc);
	void setHeight(int digitalValue);
};

#endif /* SRC_HEIGHTSENSOR_H_ */
