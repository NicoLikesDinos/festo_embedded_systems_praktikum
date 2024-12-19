/*
 * ContextCalibrationData.h
 *
 *  Created on: 13.12.2024
 *      Author: pfks9
 */

#ifndef SRC_CALIBRATIONFSM_CONTEXTCALIBRATIONDATA_H_
#define SRC_CALIBRATIONFSM_CONTEXTCALIBRATIONDATA_H_

#include <iostream>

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

class ContextCalibrationData {
public:
	ContextCalibrationData();
	virtual ~ContextCalibrationData();

	CalibrationFesto1Straight festo1FastStraight;
	CalibrationFesto1Straight festo1SlowStraight;

	CalibrationFesto2Straight festo2FastStraight;
	CalibrationFesto2Straight festo2SlowStraight;

	CalibrationFestoSorting sortingFast;
	CalibrationFestoSorting sortingSlow;

	int m_heightBelt;
	int m_heightFlat;

	int cnt_beltValues;
	int cnt_flatValues;
};

#endif /* SRC_CALIBRATIONFSM_CONTEXTCALIBRATIONDATA_H_ */
