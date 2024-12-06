/*
 * SubWaitingForReset.h
 *
 *  Created on: 06.12.2024
 *      Author: pfks9
 */

#ifndef SRC_MACHINEFSM_SUBFSMESTOP_SUBWAITINGFORRESET_H_
#define SRC_MACHINEFSM_SUBFSMESTOP_SUBWAITINGFORRESET_H_

#include "SubBaseStateEstop.h"

class SubWaitingForReset: public SubBaseStateEstop {
	void entry() override;

	TriggerProcessingState extEstopReset(uint32_t val) override;

	TriggerProcessingState resetShort(uint32_t val) override;

	TriggerProcessingState intEstop(uint32_t val) override;

	TriggerProcessingState extEstop(uint32_t val) override;
};

#endif /* SRC_MACHINEFSM_SUBFSMESTOP_SUBWAITINGFORRESET_H_ */
