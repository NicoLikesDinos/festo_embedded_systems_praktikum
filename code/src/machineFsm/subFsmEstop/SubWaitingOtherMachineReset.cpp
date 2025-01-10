/*
 * SubWaitingOtherMachineReset.cpp
 *
 *  Created on: 06.12.2024
 *      Author: pfks9
 */

#include "SubWaitingOtherMachineReset.h"
#include "SubPseudoEndStateEstop.h"
#include "SubIntEstopInit.h"
#include "SubExtEstopInit.h"

void SubWaitingOtherMachineReset::entry(){
	action->setLampsWaitingOtherMachineReset();
	LOG("[ESTOP] [SubWaitingOtherMachineReset] entry")
}

void SubWaitingOtherMachineReset::exit(){
	action->send(EXT_ESTOP_RESET, 0);
}

TriggerProcessingState SubWaitingOtherMachineReset::extEstopReset(uint32_t val){
	leavingState();
	action->setLampsEstopCleared();
	action->send(E_STOP_CLR);
	new(this) SubPseudoEndStateEstop;
	enterByDefaultEntryPoint();
	return TriggerProcessingState::endstatereached;
}

TriggerProcessingState SubWaitingOtherMachineReset::intEstop(uint32_t val){
	if(val == 1){
		leavingState();
		action->send(EXT_ESTOP, 1);
		new(this) SubIntEstopInit;
		enterByDefaultEntryPoint();
		return TriggerProcessingState::consumed;
	}
	return TriggerProcessingState::pending;
}

TriggerProcessingState SubWaitingOtherMachineReset::extEstop(uint32_t val){
	if(val == 1){
		leavingState();
		new(this) SubExtEstopInit;
		enterByDefaultEntryPoint();
		return TriggerProcessingState::consumed;
	}
	return TriggerProcessingState::pending;
}
