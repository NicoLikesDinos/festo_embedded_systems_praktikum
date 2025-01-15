/*
 * ResetMachine.h
 *
 *  Created on: 14.01.2025
 *      Author: pfks9
 */

#ifndef SRC_MACHINEFSM_ROOTFSMMACHINE_RESETMACHINE_H_
#define SRC_MACHINEFSM_ROOTFSMMACHINE_RESETMACHINE_H_

#include "BaseStateRootMachine.h"

class ResetMachine: public BaseStateRootMachine {

	void entry() override;
	void exit() override;
	void extReset(uint32_t val) override;
	void timerEvent(uint32_t val) override;

	void connectionLost(uint32_t val) override;
	void extEstop(uint32_t val) override;
	void intEstop(uint32_t val) override;

};

#endif /* SRC_MACHINEFSM_ROOTFSMMACHINE_RESETMACHINE_H_ */
