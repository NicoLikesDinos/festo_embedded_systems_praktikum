/*
 * FastTransferFesto2SubCali.cpp
 *
 *  Created on: 16.12.2024
 *      Author: pfks9
 */

#include "FastTransferFesto2SubCali.h"
#include "SynchroToSlowSubCali.h"

void FastTransferFesto2SubCali::entry() {
	action->signalCalibrationWaiting();
	action->initBeltFactors();
	LOG("[FastTransferFesto2SubCali] entry")
}

TriggerProcessingState FastTransferFesto2SubCali::extLightBarrier3(uint32_t val) {
	action->handleFastExtLightBarrier3(val);
	if(val == 1){
		action->signalCalibrationDoing();
		action->motorFast();
	}
	return TriggerProcessingState::consumed;
}

TriggerProcessingState FastTransferFesto2SubCali::lightBarrier1(uint32_t val) {
	action->handleFastLightBarrier1(val);
	action->send(EXT_LB1, val);
	return TriggerProcessingState::consumed;
}

TriggerProcessingState FastTransferFesto2SubCali::heightSensorSample(uint32_t val) {
	action->handleFastHeightSample(val);
	return TriggerProcessingState::consumed;
}

TriggerProcessingState FastTransferFesto2SubCali::lightBarrier2(uint32_t val) {
	action->handleFastLightBarrier2(val);
	LOG("[FastTransferFesto2SubCali] ::lightBarrier2 val: "<< val)
	if(val == 1){
		action->letItemPass();
		LOG("[FastTransferFesto2SubCali] letItemPass()")
	}
	return TriggerProcessingState::consumed;
}

TriggerProcessingState FastTransferFesto2SubCali::metal(uint32_t val) {
	action->handleFastMetal(val);
	return TriggerProcessingState::consumed;
}

TriggerProcessingState FastTransferFesto2SubCali::lightBarrier3(uint32_t val) {
	action->handleFastLightBarrier3(val);
	if(val == 1){
		action->signalCalibrationWaiting();
		action->motorStop();
	}
	return TriggerProcessingState::consumed;
}

TriggerProcessingState FastTransferFesto2SubCali::startShort(uint32_t val) {
	leavingState();
	new(this)SynchroToSlowSubCali;
	enterByDefaultEntryPoint();
	return TriggerProcessingState::consumed;
}
