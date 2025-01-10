/*
 * WaitingForMachineRunningItemHandoverFestoTwo.h
 *
 *  Created on: 10.01.2025
 *      Author: infwfn966
 */

#ifndef SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ITEMHANDOVERFESTOTWOFSMSTATES_WAITINGFORMACHINERUNNINGITEMHANDOVERFESTOTWO_H_
#define SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ITEMHANDOVERFESTOTWOFSMSTATES_WAITINGFORMACHINERUNNINGITEMHANDOVERFESTOTWO_H_

#include "BaseStateItemHandoverFestoTwo.h"

class WaitingForMachineRunningItemHandoverFestoTwo: public BaseStateItemHandoverFestoTwo {
public:
	WaitingForMachineRunningItemHandoverFestoTwo();
	virtual ~WaitingForMachineRunningItemHandoverFestoTwo();

	void printState() override {LOG("[ItemHandoverFestoTwo] WaitingForMachineRunningItemHandoverFestoTwo");};

	void entry() override;
	void running(uint32_t val) override;
};

#endif /* SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ITEMHANDOVERFESTOTWOFSMSTATES_WAITINGFORMACHINERUNNINGITEMHANDOVERFESTOTWO_H_ */
