/*
 * SynchroToSlowSubCali.cpp
 *
 *  Created on: 16.12.2024
 *      Author: pfks9
 */

#include "SynchroToSlowSubCali.h"
#include "SlowTransferFesto1SubCali.h"
#include "SlowTransferFesto2SubCali.h"

void SynchroToSlowSubCali::entry(){
	action->signalCalibrationDoing();
	action->setRepeatingTimer();
	action->send(EXT_CALIBRATION);
	action->signalCalibrationDoing();
}

void SynchroToSlowSubCali::exit(){
	action->stopRepeatingTimer();
	action->send(EXT_CALIBRATION);
}

TriggerProcessingState SynchroToSlowSubCali::timerEvent(uint32_t val){
	action->send(EXT_CALIBRATION);
	return TriggerProcessingState::consumed;
}

TriggerProcessingState SynchroToSlowSubCali::syncEvent(uint32_t val){
	leavingState();
	if(g_isFesto1){
		new(this)SlowTransferFesto1SubCali;
	}else{
		new(this)SlowTransferFesto2SubCali;
	}
	enterByDefaultEntryPoint();
	return TriggerProcessingState::consumed;
}
