/*
 * Calibrator.h
 *
 *  Created on: 07.12.2024
 *      Author: pfks9
 *
 *      not to be used, some ideas can be taken from here but don't use this class!!!
 */

#ifndef SRC_CALIBRATOR_H_
#define SRC_CALIBRATOR_H_

#include "DispatcherClient.h"
#include "Events.h"
#include "context/MotorContext.h"
#include <iostream>
#include <chrono>
#include <vector>
#include <thread>

struct CalibrationFesto1Straight{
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
	uint32_t lb1F2Detected;
	uint32_t lb1F2Free;
};

struct CalibrationFesto2Straight{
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
};

struct CalibrationFestoSorting{
	uint32_t lb1Detected;
	uint32_t lb1Free;
	uint32_t hsDetected;
	uint32_t hsFree;
	uint32_t MetalDetected;
	uint32_t MetalFree;
	uint32_t lb2Detected;
	uint32_t lb2Free;
	uint32_t lb4Detected;
	uint32_t lb4Free;
};


enum straigthEvents1{
	ST1_LB1_DETECTED,
	ST1_LB1_FREE,
	ST1_LB2_DETECTED,
	ST1_LB2_FREE,
	ST1_LB3_DETECTED,
	ST1_LB3_FREE,
	ST1_HS_DETECTED,
	ST1_HS_FREE,
	ST1_EXT_LB1_DETECTED,
	ST1_EXT_LB1_FREE,
};

enum straigthEvents2{
	ST2_LB1_DETECTED,
	ST2_LB1_FREE,
	ST2_LB2_DETECTED,
	ST2_LB2_FREE,
	ST2_LB3_DETECTED,
	ST2_LB3_FREE,
	ST2_HS_DETECTED,
	ST2_HS_FREE,
	ST2_EXT_LB3_DETECTED,
	ST2_EXT_LB3_FREE,
};

enum sortingEvents{
	SRT_LB1_DETECTED,
	SRT_LB1_FREE,
	SRT_LB2_DETECTED,
	SRT_LB2_FREE,
	SRT_LB4_DETECTED,
	SRT_LB4_FREE,
	SRT_HS_DETECTED,
	SRT_HS_FREE,
	SRT_METAL_DETECTED,
	SRT_METAL_FREE,
};


class Calibrator: public DispatcherClient {
public:
	Calibrator(MotorContext *motorContext);
	virtual ~Calibrator();

private:
	bool m_running;
	bool m_waitingForAnswer;
	int m_cycle;		//even = Waiting 1 = Fast, 3 = Slow, 5 = FastSlide, 7 = SlowSlide
	uint32_t m_beltHeight;
	uint32_t m_itemHeight;
	uint32_t m_digitPerMillimeter;

	MotorContext *m_motorContext;

	CalibrationFesto1Straight festo1Fast;
	CalibrationFesto1Straight festo1Slow;
	CalibrationFestoSorting festo1FastSlide;
	CalibrationFestoSorting festo1SlowSlide;

	CalibrationFesto2Straight festo2Fast;
	CalibrationFesto2Straight festo2Slow;
	CalibrationFestoSorting festo2FastSlide;
	CalibrationFestoSorting festo2SlowSlide;

	std::thread m_calibrationThread;
	std::thread m_syncCalibrationThread;
	std::thread m_getDataThread;

	void CalibrationRoutine();
	void routineSubs(bool fast, bool slide, bool last);
	void syncCalibration();
	void calibrationFesto1Straight(CalibrationFesto1Straight *calibrationData, BeltSpeedMessage::BeltSpeed speed);
	void calibrationFesto2Straight(CalibrationFesto2Straight *calibrationData, BeltSpeedMessage::BeltSpeed speed);
	void calibrationFestoSorting(CalibrationFestoSorting *calibrationData, BeltSpeedMessage::BeltSpeed speed);
	void evalCalibrationData();
	void heightCalibration();
	void pusherFlipper();
	void subscribeEvents();

	int eventsToSubscribeCalibrator [15] = {
		LB1,
		LB2,
		LB3,
		LB4,
		METAL,
		EXT_LB1,
		EXT_LB3,
		CALIBRATION,
		EXT_CALIBRATION,
		E_STOP,
		EXT_ESTOP,
		CONNECTION_LOST,
		KILL_THREAD,
		START_SHORT,
		HS_SAMPLE
	};
};

#endif /* SRC_CALIBRATOR_H_ */
