/*
 * Calibrator.h
 *
 *  Created on: 07.12.2024
 *      Author: pfks9
 */

#ifndef SRC_CALIBRATOR_H_
#define SRC_CALIBRATOR_H_

#include "DispatcherClient.h"
#include "Events.h"
#include <iostream>
#include <chrono>
#include <vector>
#include <thread>

struct CalibrationFesto1{
	uint32_t lb1Detected;
	uint32_t lb1Free;
	uint32_t hsDetected;
	uint32_t hsFree;
	uint32_t MetalDetected;
	uint32_t MetalFree;
	uint32_t lb2Detected;
	uint32_t lb2Free;
	uint32_t lb3Detected;
	uint32_t lb3Free;
	uint32_t lb4Detected;
	uint32_t lb4Free;
	uint32_t lb1F2Detected;
	uint32_t lb1F2Free;
};

struct CalibrationFesto2{
	uint32_t lb3F1Detected;
	uint32_t lb3F1Free;
	uint32_t lb1Detected;
	uint32_t lb1Free;
	uint32_t hsDetected;
	uint32_t hsFree;
	uint32_t MetalDetected;
	uint32_t MetalFree;
	uint32_t lb2Detected;
	uint32_t lb2Free;
	uint32_t lb3Detected;
	uint32_t lb3Free;
	uint32_t lb4Detected;
	uint32_t lb4Free;
};

class Calibrator: public DispatcherClient {
public:
	Calibrator();
	virtual ~Calibrator();

private:
	bool m_running;
	bool m_waitingForAnswer;
	int m_cycle;		//even = Waiting 1 = Fast, 3 = Slow, 5 = FastSlide, 7 = SlowSlide

	CalibrationFesto1 festo1Fast;
	CalibrationFesto1 festo1Slow;
	CalibrationFesto1 festo1FastSlide;
	CalibrationFesto1 festo1SlowSlide;

	CalibrationFesto2 festo2Fast;
	CalibrationFesto2 festo2Slow;
	CalibrationFesto2 festo2FastSlide;
	CalibrationFesto2 festo2SlowSlide;

	std::thread m_calibrationThread;
	std::thread m_syncCalibrationThread;
	std::thread m_getDataThread;

	void CalibrationRoutine();
	void calibrationFesto1Straight(CalibrationFesto1 *calibrationData, MotorContext::BeltSpeed);
};

#endif /* SRC_CALIBRATOR_H_ */
