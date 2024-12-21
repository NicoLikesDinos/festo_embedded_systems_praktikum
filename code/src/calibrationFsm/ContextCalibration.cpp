/*
 * ContextCalibration.cpp
 *
 *  Created on: 13.12.2024
 *      Author: pfks9
 */

#include "ContextCalibration.h"

ContextCalibration::ContextCalibration(ActionsCalibration *shared_action) {
	action = shared_action;

	state = new PseudoStartStateRootCalibration();

	state->initSubStateMachines();

	state->setData(&data);
	state->setAction(shared_action);
	shared_action->setCalibrationData(&data);
	state->enterViaPseudoStart();
}

ContextCalibration::~ContextCalibration() {
	delete state;
}


void ContextCalibration::lightBarrier1(uint32_t val){
	state->lightBarrier1(val);
}

void ContextCalibration::heightSensorSample(uint32_t val){
	state->heightSensorSample(val);
}

void ContextCalibration::lightBarrier2(uint32_t val){
	state->lightBarrier2(val);
}

void ContextCalibration::metal(uint32_t val){
	state->metal(val);
}

void ContextCalibration::sortingAnswer(uint32_t val){
	state->sortingAnswer(val);
}

void ContextCalibration::lightBarrier3(uint32_t val){
	state->lightBarrier3(val);
}

void ContextCalibration::lightBarrier4(uint32_t val){
	state->lightBarrier4(val);
}

void ContextCalibration::extLightBarrier3(uint32_t val){
	state->extLightBarrier3(val);
}

void ContextCalibration::extLightBarrier1(uint32_t val){
	state->extLightBarrier1(val);
}

void ContextCalibration::startShort(uint32_t val){
	state->startShort(val);
}

void ContextCalibration::timerEvent(uint32_t val){
	state->timerEvent(val);
}

void ContextCalibration::syncEvent(uint32_t val){
	state->syncEvent(val);
}

void ContextCalibration::intEstop(uint32_t val){
	state->intEstop(val);
}

void ContextCalibration::extEstop(uint32_t val){
	state->extEstop(val);
}

void ContextCalibration::connectionLost(uint32_t val){
	state->connectionLost(val);
}

void ContextCalibration::startCalibration(uint32_t val){
	state->startCalibration(val);
}
