/*
 * SubWaitingForFirstResetDetectable.h
 *
 *  Created on: 04.12.2024
 *      Author: pfks9
 */

#ifndef SRC_MACHINEFSM_SUBFSMOPERATIONERROR_SUBWAITINGFORFIRSTRESETDETECTABLE_H_
#define SRC_MACHINEFSM_SUBFSMOPERATIONERROR_SUBWAITINGFORFIRSTRESETDETECTABLE_H_

#include "SubBaseStateOperationError.h"

class SubWaitingForFirstResetDetectable: public SubBaseStateOperationError {
public:
	void entry() override;

	TriggerProcessingState resetShort(uint32_t val) override;

	TriggerProcessingState timerEvent(uint32_t val) override;
};

#endif /* SRC_MACHINEFSM_SUBFSMOPERATIONERROR_SUBWAITINGFORFIRSTRESETDETECTABLE_H_ */
