/*
 * SubWaitingForResetToContinueNonDetect.h
 *
 *  Created on: 04.12.2024
 *      Author: pfks9
 */

#ifndef SRC_MACHINEFSM_SUBFSMOPERATIONERROR_SUBWAITINGFORRESETTOCONTINUENONDETECT_H_
#define SRC_MACHINEFSM_SUBFSMOPERATIONERROR_SUBWAITINGFORRESETTOCONTINUENONDETECT_H_

#include "SubBaseStateOperationError.h"

class SubWaitingForResetToContinueNonDetect: public SubBaseStateOperationError {
public:
	void entry() override;

	TriggerProcessingState resetShort(uint32_t val) override;
};

#endif /* SRC_MACHINEFSM_SUBFSMOPERATIONERROR_SUBWAITINGFORRESETTOCONTINUENONDETECT_H_ */
