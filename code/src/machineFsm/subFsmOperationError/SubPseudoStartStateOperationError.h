/*
 * SubPseudoStartStateOperationError.h
 *
 *  Created on: 05.12.2024
 *      Author: pfks9
 */

#ifndef SRC_MACHINEFSM_SUBFSMOPERATIONERROR_SUBPSEUDOSTARTSTATEOPERATIONERROR_H_
#define SRC_MACHINEFSM_SUBFSMOPERATIONERROR_SUBPSEUDOSTARTSTATEOPERATIONERROR_H_

#include "SubBaseStateOperationError.h"

class SubPseudoStartStateOperationError : public SubBaseStateOperationError {
public:
	bool isPseudoStartState() override {return true;};

};



#endif /* SRC_MACHINEFSM_SUBFSMOPERATIONERROR_SUBPSEUDOSTARTSTATEOPERATIONERROR_H_ */
