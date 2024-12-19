/*
 * InitSubCali.cpp
 *
 *  Created on: 16.12.2024
 *      Author: pfks9
 */

#include "InitSubCali.h"
#include "HeightBeltSubCali.h"

void InitSubCali::entry(){
	action->signalCalibrationWaiting();
}


TriggerProcessingState InitSubCali::startShort(uint32_t val){
	leavingState();
	action->writeNokCalibrationFile();
	action->pusherFlipperCali();
	new(this) HeightBeltSubCali;
	enterByDefaultEntryPoint();
	return TriggerProcessingState::consumed;
}
