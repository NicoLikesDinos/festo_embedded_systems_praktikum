/*
 * SubEstopInBoth.h
 *
 *  Created on: 06.12.2024
 *      Author: pfks9
 */

#ifndef SRC_MACHINEFSM_SUBFSMESTOP_SUBESTOPINBOTH_H_
#define SRC_MACHINEFSM_SUBFSMESTOP_SUBESTOPINBOTH_H_

#include "SubBaseStateEstop.h"

class SubEstopInBoth: public SubBaseStateEstop {
	void entry() override;

	TriggerProcessingState intEstop(uint32_t val) override;

	TriggerProcessingState extEstop(uint32_t val) override;
};

#endif /* SRC_MACHINEFSM_SUBFSMESTOP_SUBESTOPINBOTH_H_ */
