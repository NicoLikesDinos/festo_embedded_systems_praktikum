/*
 * SubWaitingForFirstResetNonDetect.h
 *
 *  Created on: 04.12.2024
 *      Author: pfks9
 */

#ifndef SRC_MACHINEFSM_SUBFSMOPERATIONERROR_SUBWAITINGFORFIRSTRESETNONDETECT_H_
#define SRC_MACHINEFSM_SUBFSMOPERATIONERROR_SUBWAITINGFORFIRSTRESETNONDETECT_H_

#include "SubBaseStateOperationError.h"
#include "../../subFsmCommon/TriggerProcessingState.h"

class SubWaitingForFirstResetNonDetect: public SubBaseStateOperationError {
public:
	void entry() override;

	TriggerProcessingState resetShort(uint32_t val) override;
};

#endif /* SRC_MACHINEFSM_SUBFSMOPERATIONERROR_SUBWAITINGFORFIRSTRESETNONDETECT_H_ */
