/*
 * PseudoStartStateRootMachine.h
 *
 *  Created on: 04.12.2024
 *      Author: pfks9
 */

#ifndef SRC_MACHINEFSM_ROOTFSMMACHINE_PSEUDOSTARTSTATEROOTMACHINE_H_
#define SRC_MACHINEFSM_ROOTFSMMACHINE_PSEUDOSTARTSTATEROOTMACHINE_H_

#include "BaseStateRootMachine.h"

class PseudoStartStateRootMachine : public BaseStateRootMachine {
public:
	bool isPseudoStartState() override;

};

#endif /* SRC_MACHINEFSM_ROOTFSMMACHINE_PSEUDOSTARTSTATEROOTMACHINE_H_ */
