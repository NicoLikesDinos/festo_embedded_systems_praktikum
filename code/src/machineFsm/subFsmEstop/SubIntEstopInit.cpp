/*
 * SubIntEstopInit.cpp
 *
 *  Created on: 06.12.2024
 *      Author: pfks9
 */

#include "SubIntEstopInit.h"
#include "SubCheckSensorsClear.h"
#include "SubEstopInBoth.h"

void SubIntEstopInit::entry(){
	action->send(EXT_ESTOP, 1);
	action->lampsShowEstop();
}

TriggerProcessingState SubIntEstopInit::intEstop(uint32_t val){
	if(val == 0){
		leavingState();
		action->send(EXT_ESTOP, 0);
		new(this) SubCheckSensorsClear;
		enterByDefaultEntryPoint();
		return TriggerProcessingState::consumed;
	}
	return TriggerProcessingState::pending;
}

TriggerProcessingState SubIntEstopInit::extEstop(uint32_t val){
	if(val == 1){
		leavingState();
		new(this) SubEstopInBoth;
		enterByDefaultEntryPoint();
		return TriggerProcessingState::consumed;
	}
	perror("SubIntEstopInit got extEstop(val) != 1");
	return TriggerProcessingState::pending;
}

