/*
 * IdleCalibration.cpp
 *
 *  Created on: 19.12.2024
 *      Author: pfks9
 */

#include "IdleCalibration.h"
#include "InitCalibration.h"

void IdleCalibration::entry(){
}

void IdleCalibration::startCalibration(uint32_t val){
	if (val == 1){
		leavingState();
		new(this) InitCalibration;
		enterByDefaultEntryPoint();
	}
}
