/*
 * SlowTransferFesto2SubCali.cpp
 *
 *  Created on: 16.12.2024
 *      Author: pfks9
 */

#include "SlowTransferFesto2SubCali.h"
#include "SortingFastSubCali.h"

void SlowTransferFesto2SubCali::entry() {
	action->signalCalibrationWaiting();
	action->initBeltFactors();
}

TriggerProcessingState SlowTransferFesto2SubCali::extLightBarrier3(uint32_t val) {
	action->handleSlowExtLightBarrier3(val);
	if(val == 1){
		action->signalCalibrationDoing();
		action->motorSlow();
	}
	return TriggerProcessingState::consumed;
}

TriggerProcessingState SlowTransferFesto2SubCali::lightBarrier1(uint32_t val) {
	action->handleSlowLightBarrier1(val);
	action->send(EXT_LB1, val);
	return TriggerProcessingState::consumed;
}

TriggerProcessingState SlowTransferFesto2SubCali::heightSensorSample(uint32_t val) {
	action->handleSlowHeightSample(val);
	return TriggerProcessingState::consumed;
}

TriggerProcessingState SlowTransferFesto2SubCali::lightBarrier2(uint32_t val) {
	action->handleSlowLightBarrier2(val);
	if(val == 1){
		action->letItemPass();
	}
	return TriggerProcessingState::consumed;
}

TriggerProcessingState SlowTransferFesto2SubCali::metal(uint32_t val) {
	action->handleSlowMetal(val);
	return TriggerProcessingState::consumed;
}

TriggerProcessingState SlowTransferFesto2SubCali::lightBarrier3(uint32_t val) {
	action->handleSlowLightBarrier3(val);
	if(val == 1){
		action->signalCalibrationWaiting();
		action->motorStop();
	}
	return TriggerProcessingState::consumed;
}

TriggerProcessingState SlowTransferFesto2SubCali::startShort(uint32_t val) {
	leavingState();
	new(this)SortingFastSubCali;
	enterByDefaultEntryPoint();
	return TriggerProcessingState::consumed;
}
