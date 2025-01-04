/*
 * SortingSlowSubCali.cpp
 *
 *  Created on: 16.12.2024
 *      Author: pfks9
 */

#include "SortingSlowSubCali.h"
#include "PseudoEndStateSubCali.h"

void SortingSlowSubCali::entry() {
	action->signalCalibrationWaiting();
	LOG("[SortingSlowSubCali] entry")
}

TriggerProcessingState SortingSlowSubCali::lightBarrier1(uint32_t val) {
	action->handleSlowSortingLightBarrier1(val);
	if(val == 1){
		action->signalCalibrationDoing();
		action->motorSlow();
	}
	return TriggerProcessingState::consumed;
}

TriggerProcessingState SortingSlowSubCali::heightSensorSample(uint32_t val) {
	action->handleSlowSortingHeightSample(val);
	return TriggerProcessingState::consumed;
}

TriggerProcessingState SortingSlowSubCali::lightBarrier2(uint32_t val) {
	action->handleSlowSortingLightBarrier2(val);
	if(val == 1){
		action->sortItemOut();
	}
	return TriggerProcessingState::consumed;
}

TriggerProcessingState SortingSlowSubCali::metal(uint32_t val) {
	action->handleSlowSortingMetal(val);
	return TriggerProcessingState::consumed;
}

TriggerProcessingState SortingSlowSubCali::lightBarrier4(uint32_t val) {
	action->handleSlowSortingLightBarrier4(val);
	if(val == 0){
		action->signalCalibrationWaiting();
		action->motorStop();
	}
	return TriggerProcessingState::consumed;
}

TriggerProcessingState SortingSlowSubCali::startShort(uint32_t val) {
	action->writeCalibrationFileOK();
	action->motorUnregister();
	action->send(CALIBRATION, 0);
	leavingState();
	new(this) PseudoEndStateSubCali;
	enterByDefaultEntryPoint();
	return TriggerProcessingState::endstatereached;
}
