/*
 * RunningMachine.h
 *
 *  Created on: 04.12.2024
 *      Author: pfks9
 */

#ifndef SRC_MACHINEFSM_ROOTFSMMACHINE_RUNNINGMACHINE_H_
#define SRC_MACHINEFSM_ROOTFSMMACHINE_RUNNINGMACHINE_H_

#include "BaseStateRootMachine.h"

class RunningMachine: public BaseStateRootMachine {
public:
	void entry() override;
	void stopShort(uint32_t val) override;

	void errorItemLost(uint32_t val) override;
    void errorUnexpectedEvent(uint32_t val)override;
    void errorSwitchedItem(uint32_t val)override;
    void errorSorting(uint32_t val)override;
    void errorStuckItem(uint32_t val)override;
    void errorTooHigh(uint32_t val)override;

	void connectionLost(uint32_t val) override;
	void extEstop(uint32_t val) override;
	void intEstop(uint32_t val) override;
};

#endif /* SRC_MACHINEFSM_ROOTFSMMACHINE_RUNNINGMACHINE_H_ */
