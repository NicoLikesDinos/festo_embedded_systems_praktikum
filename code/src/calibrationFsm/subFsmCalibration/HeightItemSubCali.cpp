/*
 * HeightItemSubCali.cpp
 *
 *  Created on: 16.12.2024
 *      Author: pfks9
 */

#include "HeightItemSubCali.h"
#include "SynchroToFastSubCali.h"

void HeightItemSubCali::entry(){
	action->signalCalibrationDoing();
	action->requestUnfilteredHeightValues();
	LOG("[HeightItemSubCali] entry")
}

void HeightItemSubCali::exit(){
	action->calibrateHeightSensorItem();
}

TriggerProcessingState HeightItemSubCali::heightSensorSample(uint32_t val){
	//LOG("[HeightItemSubCali] getting heightSensorSample" << (int)val)
	if(! action->processItemSample(val)){
		action->signalCalibrationWaiting();
		action->requestFilteredHeightValues();
		LOG("[HeightItemSubCali] enough")
	}
	return TriggerProcessingState::consumed;
}

TriggerProcessingState HeightItemSubCali::startShort(uint32_t val){
	leavingState();
	new(this) SynchroToFastSubCali;
	enterByDefaultEntryPoint();
	return TriggerProcessingState::consumed;
}
