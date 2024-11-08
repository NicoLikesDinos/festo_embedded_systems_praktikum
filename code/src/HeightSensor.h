/*
 * HeightSensor.h
 *
 *  Created on: 30.10.2024
 *      Author: Nico
 */

#ifndef SRC_HEIGHTSENSOR_H_
#define SRC_HEIGHTSENSOR_H_

#include <thread>

class ADC;
class TSCADC;

class HeightSensor {
public:
	HeightSensor();
	virtual ~HeightSensor();

	bool init();
	bool startMeasurement();
	bool stopMeasurement();

	int getHeight();
	float getHeightMM();

private:
	void receivingRoutine(int channelID, ADC *adc);

	void setHeight(int digitalValue);

	int m_height;

	int m_chanID;
	int m_conID;
	std::thread m_receivingThread;
	TSCADC* m_tsc;
	ADC* m_adc;
};

#endif /* SRC_HEIGHTSENSOR_H_ */
