/*
 * SubExtEstopInit.cpp
 *
 *  Created on: 06.12.2024
 *      Author: pfks9
 */

#include "SubExtEstopInit.h"

void SubExtEstopInit::entry(){
	action->lampsShowEstop();
}

TriggerProcessingState SubExtEstopInit::intEstop(uint32_t val){
	if(val == 1){
		leavingState();
		action->send(EXT_ESTOP, 0);
		new(this) SubEstopInBoth;
		enterByDefaultEntryPoint();
	}
	return TriggerProcessingState::consumed;
}

TriggerProcessingState SubExtEstopInit::extEstop(uint32_t val){
	if(val == 0){
		leavingState();
		new(this) SubEstopInBoth;
		enterByDefaultEntryPoint();
		return TriggerProcessingState::consumed;
	}
	return TriggerProcessingState::consumed;
}
