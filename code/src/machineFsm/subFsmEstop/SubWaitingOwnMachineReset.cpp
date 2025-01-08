/*
 * SubWaitingOwnMachineReset.cpp
 *
 *  Created on: 06.12.2024
 *      Author: pfks9
 */

#include "SubWaitingOwnMachineReset.h"
#include "SubPseudoEndStateEstop.h"
#include "SubIntEstopInit.h"
#include "SubExtEstopInit.h"

void SubWaitingOwnMachineReset::entry(){
	LOG("[ESTOP] [SubWaitingOwnMachineReset] entry")
}

TriggerProcessingState SubWaitingOwnMachineReset::resetShort(uint32_t val){
	leavingState();
	action->send(EXT_ESTOP_RESET);
	action->setLampsEstopCleared();
	action->send(E_STOP_CLR);
	new(this) SubPseudoEndStateEstop;
	enterByDefaultEntryPoint();
	return TriggerProcessingState::endstatereached;
}

TriggerProcessingState SubWaitingOwnMachineReset::intEstop(uint32_t val){
	if(val == 1){
		leavingState();
		action->send(EXT_ESTOP, 1);
		new(this) SubIntEstopInit;
		enterByDefaultEntryPoint();
		return TriggerProcessingState::consumed;
	}
	return TriggerProcessingState::pending;
}

TriggerProcessingState SubWaitingOwnMachineReset::extEstop(uint32_t val){
	if(val == 1){
		leavingState();
		new(this) SubExtEstopInit;
		enterByDefaultEntryPoint();
		return TriggerProcessingState::consumed;
	}
	return TriggerProcessingState::pending;
}
