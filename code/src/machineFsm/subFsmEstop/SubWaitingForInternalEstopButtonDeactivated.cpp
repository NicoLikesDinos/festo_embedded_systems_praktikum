/*
 * SubWaitingForInternalEstopButtonDeactivated.cpp
 *
 *  Created on: 06.12.2024
 *      Author: pfks9
 */

#include "SubWaitingForInternalEstopButtonDeactivated.h"
#include "SubCheckSensorsClear.h"
#include "SubEstopInBoth.h"

TriggerProcessingState SubWaitingForInternalEstopButtonDeactivated::intEstop(uint32_t val){
	if(val == 0){
		leavingState();
		action->send(EXT_ESTOP, 0);
		new(this) SubCheckSensorsClear;
		enterByDefaultEntryPoint();
		return TriggerProcessingState::consumed;
	}
	return TriggerProcessingState::pending;
}

TriggerProcessingState SubWaitingForInternalEstopButtonDeactivated::extEstop(uint32_t val){
	if(val == 1){
		leavingState();
		new(this) SubEstopInBoth;
		enterByDefaultEntryPoint();
		return TriggerProcessingState::consumed;
	}
	return TriggerProcessingState::pending;
}
