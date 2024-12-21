/*
 * SlowTransferFesto1SubCali.cpp
 *
 *  Created on: 16.12.2024
 *      Author: pfks9
 */

#include "SlowTransferFesto1SubCali.h"
#include "SortingFastSubCali.h"

void SlowTransferFesto1SubCali::entry() {
	action->signalCalibrationWaiting();
}

TriggerProcessingState SlowTransferFesto1SubCali::lightBarrier1(uint32_t val) {
	action->handleSlowLightBarrier1(val);
	if(val == 1){
		action->signalCalibrationDoing();
		action->motorSlow();
	}
	return TriggerProcessingState::consumed;
}

TriggerProcessingState SlowTransferFesto1SubCali::heightSensorSample(uint32_t val) {
	action->handleSlowHeightSample(val);
	return TriggerProcessingState::consumed;
}

TriggerProcessingState SlowTransferFesto1SubCali::lightBarrier2(uint32_t val) {
	action->handleSlowLightBarrier2(val);
	if(val == 1){
		action->letItemPass();
	}
	return TriggerProcessingState::consumed;
}

TriggerProcessingState SlowTransferFesto1SubCali::metal(uint32_t val) {
	action->handleSlowMetal(val);
	return TriggerProcessingState::consumed;
}

TriggerProcessingState SlowTransferFesto1SubCali::lightBarrier3(uint32_t val) {
	action->handleSlowLightBarrier3(val);
	action->send(EXT_LB3, val);
	return TriggerProcessingState::consumed;
}

TriggerProcessingState SlowTransferFesto1SubCali::extLightBarrier1(uint32_t val) {
	action->handleSlowExtLightBarrier1(val);
	if(val == 0){
		action->signalCalibrationWaiting();
		action->motorStop();
	}
	return TriggerProcessingState::consumed;
}

TriggerProcessingState SlowTransferFesto1SubCali::startShort(uint32_t val) {
	leavingState();
	new(this)SortingFastSubCali;
	enterByDefaultEntryPoint();
	return TriggerProcessingState::consumed;
}
