/*
 * WaitingForConnectionEstMachine.h
 *
 *  Created on: 04.12.2024
 *      Author: pfks9
 */

#ifndef SRC_MACHINEFSM_ROOTFSMMACHINE_WAITINGFORCONNECTIONESTMACHINE_H_
#define SRC_MACHINEFSM_ROOTFSMMACHINE_WAITINGFORCONNECTIONESTMACHINE_H_

#include "BaseStateRootMachine.h"

class WaitingForConnectionEstMachine: public BaseStateRootMachine {
public:
	void entry() override;
	void connectionEst(uint32_t val) override;
};

#endif /* SRC_MACHINEFSM_ROOTFSMMACHINE_WAITINGFORCONNECTIONESTMACHINE_H_ */
