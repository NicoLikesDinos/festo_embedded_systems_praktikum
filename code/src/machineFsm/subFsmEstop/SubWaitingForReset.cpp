/*
 * SubWaitingForReset.cpp
 *
 *  Created on: 06.12.2024
 *      Author: pfks9
 */

#include "SubWaitingForReset.h"
#include "SubWaitingOtherMachineReset.h"
#include "SubWaitingOwnMachineReset.h"
#include "SubIntEstopInit.h"
#include "SubExtEstopInit.h"

void SubWaitingForReset::entry(){
	action->deleteAllItems();
	LOG("XXXXXXXXXXXXXXXXXXXXX[SubWaitingForReset]::entry")
}

TriggerProcessingState SubWaitingForReset::resetShort(uint32_t val){
	leavingState();
	action->send(EXT_ESTOP_RESET, 0);
	new(this) SubWaitingOtherMachineReset;
	enterByDefaultEntryPoint();
	return TriggerProcessingState::consumed;
}

TriggerProcessingState SubWaitingForReset::extEstopReset(uint32_t val){
	leavingState();
	new(this) SubWaitingOwnMachineReset;
	enterByDefaultEntryPoint();
	return TriggerProcessingState::consumed;
}

TriggerProcessingState SubWaitingForReset::intEstop(uint32_t val){
	if(val == 1){
		leavingState();
		action->send(EXT_ESTOP, 1);
		new(this) SubIntEstopInit;
		enterByDefaultEntryPoint();
		return TriggerProcessingState::consumed;
	}
	return TriggerProcessingState::pending;
}

TriggerProcessingState SubWaitingForReset::extEstop(uint32_t val){
	if(val == 1){
		leavingState();
		new(this) SubExtEstopInit;
		enterByDefaultEntryPoint();
		return TriggerProcessingState::consumed;
	}
	return TriggerProcessingState::pending;
}
