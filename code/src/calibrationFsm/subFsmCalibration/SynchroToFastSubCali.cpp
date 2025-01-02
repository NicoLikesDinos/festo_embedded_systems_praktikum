/*
 * SynchroToFastSubCali.cpp
 *
 *  Created on: 16.12.2024
 *      Author: pfks9
 */

#include "SynchroToFastSubCali.h"
#include "FastTransferFesto1SubCali.h"
#include "FastTransferFesto2SubCali.h"

void SynchroToFastSubCali::entry(){
	action->signalCalibrationDoing();
	action->setRepeatingTimer();
	action->send(EXT_CALIBRATION);
	action->signalCalibrationDoing();
	LOG("[SynchroToFastSubCali] entry")
}

void SynchroToFastSubCali::exit(){
	action->stopRepeatingTimer();
	action->send(EXT_CALIBRATION);
}

TriggerProcessingState SynchroToFastSubCali::timerEvent(uint32_t val){
	action->send(EXT_CALIBRATION);
	return TriggerProcessingState::consumed;
}

TriggerProcessingState SynchroToFastSubCali::syncEvent(uint32_t val){
	leavingState();
	if(g_isFesto1){
		new(this)FastTransferFesto1SubCali;
	}else{
		new(this)FastTransferFesto2SubCali;
	}
	enterByDefaultEntryPoint();
	return TriggerProcessingState::consumed;
}
