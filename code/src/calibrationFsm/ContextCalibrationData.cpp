/*
 * ContextCalibrationData.cpp
 *
 *  Created on: 13.12.2024
 *      Author: pfks9
 */

#include "ContextCalibrationData.h"

ContextCalibrationData::ContextCalibrationData() :
m_heightBelt(0), m_heightFlat(0), cnt_beltValues(0), cnt_flatValues(0){
	festo1FastStraight = {};
	festo1SlowStraight = {};
	festo2FastStraight = {};
	festo2SlowStraight = {};
	sortingFast = {};
	sortingSlow = {};
}

ContextCalibrationData::~ContextCalibrationData() {
}

