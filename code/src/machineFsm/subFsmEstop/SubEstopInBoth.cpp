/*
 * SubEstopInBoth.cpp
 *
 *  Created on: 06.12.2024
 *      Author: pfks9
 */

#include "SubEstopInBoth.h"
#include "SubWaitingForExternalEstopButtonDeactivated.h"
#include "SubWaitingForInternalEstopButtonDeactivated.h"

void SubEstopInBoth::entry(){
	action->lampsShowEstop();
}

TriggerProcessingState SubEstopInBoth::intEstop(uint32_t val){
	if(val == 0){
		action->send(EXT_ESTOP, 0);
		leavingState();
		new(this) SubWaitingForExternalEstopButtonDeactivated;
		enterByDefaultEntryPoint();
		return TriggerProcessingState::consumed;
	}
	return TriggerProcessingState::pending;
}

TriggerProcessingState SubEstopInBoth::extEstop(uint32_t val){
	if(val == 0){
		leavingState();
		new(this) SubWaitingForInternalEstopButtonDeactivated;
		enterByDefaultEntryPoint();
		return TriggerProcessingState::consumed;
	}
	return TriggerProcessingState::pending;
}
