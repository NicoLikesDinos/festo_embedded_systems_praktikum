/*
 * HeightBeltSubCali.cpp
 *
 *  Created on: 16.12.2024
 *      Author: pfks9
 */

#include "HeightBeltSubCali.h"
#include "HeightItemSubCali.h"

void HeightBeltSubCali::entry(){
	action->signalCalibrationDoing();
	action->requestUnfilteredHeightValues();
	LOG("[HeightBeltSubCali] entry")
}
TriggerProcessingState HeightBeltSubCali::heightSensorSample(uint32_t val){
	//LOG("[HeightBeltSubCali] getting heightSensorSample" << (int)val)
	if(! action->processBeltSample(val)){
		action->requestFilteredHeightValues();
		action->calibrateHeightSensorBelt();
		action->signalCalibrationWaiting();
		LOG("[HeightBeltSubCali] enough")
	}
	return TriggerProcessingState::consumed;
}

TriggerProcessingState HeightBeltSubCali::startShort(uint32_t val){
	leavingState();
	new(this) HeightItemSubCali;
	enterByDefaultEntryPoint();
	return TriggerProcessingState::consumed;
}
