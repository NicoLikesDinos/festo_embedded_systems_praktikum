/*
 * SubPseudoEndStateOperationError.h
 *
 *  Created on: 05.12.2024
 *      Author: pfks9
 */

#ifndef SRC_MACHINEFSM_SUBFSMOPERATIONERROR_SUBPSEUDOENDSTATEOPERATIONERROR_H_
#define SRC_MACHINEFSM_SUBFSMOPERATIONERROR_SUBPSEUDOENDSTATEOPERATIONERROR_H_

#include "SubBaseStateOperationError.h"

class SubPseudoEndStateOperationError : public SubBaseStateOperationError {
public:
    bool isPseudoEndState() override {return true;};

};

#endif /* SRC_MACHINEFSM_SUBFSMOPERATIONERROR_SUBPSEUDOENDSTATEOPERATIONERROR_H_ */
