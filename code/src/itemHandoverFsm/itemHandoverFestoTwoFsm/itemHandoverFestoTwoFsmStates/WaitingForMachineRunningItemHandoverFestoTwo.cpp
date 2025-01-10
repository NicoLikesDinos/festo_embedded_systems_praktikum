/*
 * WaitingForMachineRunningItemHandoverFestoTwo.cpp
 *
 *  Created on: 10.01.2025
 *      Author: infwfn966
 */

#include "WaitingForMachineRunningItemHandoverFestoTwo.h"
#include "WaitingForItemItemHandoverFestoTwo.h"

WaitingForMachineRunningItemHandoverFestoTwo::WaitingForMachineRunningItemHandoverFestoTwo() {
	// TODO Auto-generated constructor stub

}

WaitingForMachineRunningItemHandoverFestoTwo::~WaitingForMachineRunningItemHandoverFestoTwo() {
	// TODO Auto-generated destructor stub
}

void WaitingForMachineRunningItemHandoverFestoTwo::entry() {
    if (data->running){
    	action->send(EXT_ITEM_ACK);
		action->setStartBeltCount();
		action->send(MESSAGE_INIT_ITEM, data->itemPayload);
		new(this) WaitingForItemItemHandoverFestoTwo;
		enterByDefaultEntryPoint();
    }
}

void WaitingForMachineRunningItemHandoverFestoTwo::running(uint32_t val) {
	leavingState();
	data->running = true;
	new(this) WaitingForMachineRunningItemHandoverFestoTwo;
	enterByDefaultEntryPoint();
}
