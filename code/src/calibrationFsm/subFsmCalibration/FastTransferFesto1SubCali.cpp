/*
 * FastTransferFesto1SubCali.cpp
 *
 *  Created on: 16.12.2024
 *      Author: pfks9
 */

#include "FastTransferFesto1SubCali.h"
#include "SynchroToSlowSubCali.h"

void FastTransferFesto1SubCali::entry() {
	action->signalCalibrationWaiting();
	action->initBeltFactors();
	LOG("[FastTransferFesto1SubCali] entry")
}

TriggerProcessingState FastTransferFesto1SubCali::lightBarrier1(uint32_t val) {
	action->handleFastLightBarrier1(val);
	if(val == 1){
		action->signalCalibrationDoing();
		action->motorFast();
	}
	return TriggerProcessingState::consumed;
}

TriggerProcessingState FastTransferFesto1SubCali::heightSensorSample(uint32_t val) {
	action->handleFastHeightSample(val);
	return TriggerProcessingState::consumed;
}

TriggerProcessingState FastTransferFesto1SubCali::lightBarrier2(uint32_t val) {
	action->handleFastLightBarrier2(val);
	LOG("[FastTransferFesto1SubCali] ::lightBarrier2 val: "<< val)
	if(val == 1){
		action->letItemPass();
	}
	return TriggerProcessingState::consumed;
}

TriggerProcessingState FastTransferFesto1SubCali::metal(uint32_t val) {
	action->handleFastMetal(val);
	return TriggerProcessingState::consumed;
}

TriggerProcessingState FastTransferFesto1SubCali::lightBarrier3(uint32_t val) {
	action->handleFastLightBarrier3(val);
	action->send(EXT_LB3, val);
	return TriggerProcessingState::consumed;
}

TriggerProcessingState FastTransferFesto1SubCali::extLightBarrier1(uint32_t val) {
	action->handleFastExtLightBarrier1(val);
	if(val == 0){
		action->signalCalibrationWaiting();
		action->motorStop();
	}
	return TriggerProcessingState::consumed;
}

TriggerProcessingState FastTransferFesto1SubCali::startShort(uint32_t val) {
	leavingState();
	new(this)SynchroToSlowSubCali;
	enterByDefaultEntryPoint();
	return TriggerProcessingState::consumed;
}
