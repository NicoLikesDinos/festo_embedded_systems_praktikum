/*
 * CalibrationErrorMachine.h
 *
 *  Created on: 04.12.2024
 *      Author: pfks9
 */

#ifndef SRC_MACHINEFSM_ROOTFSMMACHINE_CALIBRATIONERRORMACHINE_H_
#define SRC_MACHINEFSM_ROOTFSMMACHINE_CALIBRATIONERRORMACHINE_H_

#include "BaseStateRootMachine.h"

class CalibrationErrorMachine: public BaseStateRootMachine {
public:
	void entry() override;
	void exit() override;
	void resetShort(uint32_t val) override;

	void connectionLost(uint32_t val) override;
	void extEstop(uint32_t val) override;
	void intEstop(uint32_t val) override;
};

#endif /* SRC_MACHINEFSM_ROOTFSMMACHINE_CALIBRATIONERRORMACHINE_H_ */
