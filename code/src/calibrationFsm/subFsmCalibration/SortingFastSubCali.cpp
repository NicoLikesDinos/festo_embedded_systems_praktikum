/*
 * SortingFastSubCali.cpp
 *
 *  Created on: 16.12.2024
 *      Author: pfks9
 */

#include "SortingFastSubCali.h"
#include "SortingSlowSubCali.h"

void SortingFastSubCali::entry() {
	action->signalCalibrationWaiting();
	LOG("[SortingFastSubCali] entry")
}

TriggerProcessingState SortingFastSubCali::lightBarrier1(uint32_t val) {
	action->handleFastSortingLightBarrier1(val);
	if(val == 1){
		action->signalCalibrationDoing();
		action->motorFast();
	}
	return TriggerProcessingState::consumed;
}

TriggerProcessingState SortingFastSubCali::heightSensorSample(uint32_t val) {
	action->handleFastSortingHeightSample(val);
	return TriggerProcessingState::consumed;
}

TriggerProcessingState SortingFastSubCali::lightBarrier2(uint32_t val) {
	action->handleFastSortingLightBarrier2(val);
	if(val == 1){
		action->sortItemOut();
	}
	return TriggerProcessingState::consumed;
}

TriggerProcessingState SortingFastSubCali::metal(uint32_t val) {
	action->handleFastSortingMetal(val);
	return TriggerProcessingState::consumed;
}

TriggerProcessingState SortingFastSubCali::lightBarrier4(uint32_t val) {
	action->handleFastSortingLightBarrier4(val);
	if(val == 0){
		action->signalCalibrationWaiting();
		action->motorStop();
	}
	return TriggerProcessingState::consumed;
}

TriggerProcessingState SortingFastSubCali::startShort(uint32_t val) {
	//action->writeCalibrationFileOK();
	leavingState();
	new(this) SortingSlowSubCali;
	enterByDefaultEntryPoint();
	return TriggerProcessingState::consumed;
}
