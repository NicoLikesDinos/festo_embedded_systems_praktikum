/*
 * IdleMachine.h
 *
 *  Created on: 04.12.2024
 *      Author: pfks9
 */

#ifndef SRC_MACHINEFSM_ROOTFSMMACHINE_IDLEMACHINE_H_
#define SRC_MACHINEFSM_ROOTFSMMACHINE_IDLEMACHINE_H_

#include "BaseStateRootMachine.h"

class IdleMachine : public BaseStateRootMachine {
public:
	void entry() override;
	void startLong(uint32_t val) override;
	void startShort(uint32_t val) override;

	void connectionLost(uint32_t val) override;
	void extEstop(uint32_t val) override;
	void intEstop(uint32_t val) override;
};

#endif /* SRC_MACHINEFSM_ROOTFSMMACHINE_IDLEMACHINE_H_ */
