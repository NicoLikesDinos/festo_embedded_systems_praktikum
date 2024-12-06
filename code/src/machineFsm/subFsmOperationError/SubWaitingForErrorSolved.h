/*
 * SubWaitingForErrorSolved.h
 *
 *  Created on: 04.12.2024
 *      Author: pfks9
 */

#ifndef SRC_MACHINEFSM_SUBFSMOPERATIONERROR_SUBWAITINGFORERRORSOLVED_H_
#define SRC_MACHINEFSM_SUBFSMOPERATIONERROR_SUBWAITINGFORERRORSOLVED_H_

#include "SubBaseStateOperationError.h"

class SubWaitingForErrorSolved: public SubBaseStateOperationError {
public:
	void entry() override;

	TriggerProcessingState timerEvent(uint32_t val) override;
};

#endif /* SRC_MACHINEFSM_SUBFSMOPERATIONERROR_SUBWAITINGFORERRORSOLVED_H_ */
