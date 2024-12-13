/*
 * SubCheckSensorsClear.cpp
 *
 *  Created on: 06.12.2024
 *      Author: pfks9
 */

#include "SubCheckSensorsClear.h"
#include "SubWaitingForReset.h"
#include "SubIntEstopInit.h"
#include "SubExtEstopInit.h"

void SubCheckSensorsClear::entry(){
	action->setLampsCheckSensorsClr();
	action->setRepeatingTimer();
	LOG("[SubCheckSensorsClear]::entry")
}

//exit not modeled explicitly but is handled in all transitions

TriggerProcessingState SubCheckSensorsClear::timerEvent(uint32_t val){
	if(action->allSensorsClear()){
		leavingState();
		action->stopRepeatingTimer();
		action->setLampsWaitingEstopReset();
		new(this) SubWaitingForReset;
		enterByDefaultEntryPoint();
		return TriggerProcessingState::consumed;
	}
	return TriggerProcessingState::pending;
}

TriggerProcessingState SubCheckSensorsClear::intEstop(uint32_t val){
	if(val == 1){
		leavingState();
		action->stopRepeatingTimer();
		action->send(EXT_ESTOP, 1);
		new(this) SubIntEstopInit;
		enterByDefaultEntryPoint();
		return TriggerProcessingState::consumed;
	}
	return TriggerProcessingState::pending;
}

TriggerProcessingState SubCheckSensorsClear::extEstop(uint32_t val){
	if(val == 1){
		leavingState();
		action->stopRepeatingTimer();
		new(this) SubExtEstopInit;
		enterByDefaultEntryPoint();
		return TriggerProcessingState::consumed;
	}
	return TriggerProcessingState::pending;
}
