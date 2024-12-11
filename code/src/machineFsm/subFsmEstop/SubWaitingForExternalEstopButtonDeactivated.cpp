/*
 * SubWaitingForExternalEstopButtonDeactivated.cpp
 *
 *  Created on: 06.12.2024
 *      Author: pfks9
 */

#include "SubWaitingForExternalEstopButtonDeactivated.h"
#include "SubEstopInBoth.h"
#include "SubCheckSensorsClear.h"

TriggerProcessingState SubWaitingForExternalEstopButtonDeactivated::intEstop(uint32_t val){
	if(val == 1){
		leavingState();
		action->send(EXT_ESTOP, 1);
		new(this) SubEstopInBoth;
		enterByDefaultEntryPoint();
		return TriggerProcessingState::consumed;
	}
	return TriggerProcessingState::pending;
}

TriggerProcessingState SubWaitingForExternalEstopButtonDeactivated::extEstop(uint32_t val){
	if(val == 0){
		leavingState();
		new(this) SubCheckSensorsClear;
		enterByDefaultEntryPoint();
		return TriggerProcessingState::consumed;
	}
	return TriggerProcessingState::pending;
}
