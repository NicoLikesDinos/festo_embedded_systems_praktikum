/*
 * SubWaitingOtherMachineReset.h
 *
 *  Created on: 06.12.2024
 *      Author: pfks9
 */

#ifndef SRC_MACHINEFSM_SUBFSMESTOP_SUBWAITINGOTHERMACHINERESET_H_
#define SRC_MACHINEFSM_SUBFSMESTOP_SUBWAITINGOTHERMACHINERESET_H_

#include "SubBaseStateEstop.h"
#include "../../subFsmCommon/TriggerProcessingState.h"

class SubWaitingOtherMachineReset: public SubBaseStateEstop {

	void entry() override;

	void exit() override;

	TriggerProcessingState extEstopReset(uint32_t val) override;

	TriggerProcessingState intEstop(uint32_t val) override;

	TriggerProcessingState extEstop(uint32_t val) override;
};

#endif /* SRC_MACHINEFSM_SUBFSMESTOP_SUBWAITINGOTHERMACHINERESET_H_ */
