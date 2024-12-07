/*
 * CalibrationMachine.h
 *
 *  Created on: 04.12.2024
 *      Author: pfks9
 */

#ifndef SRC_MACHINEFSM_ROOTFSMMACHINE_CALIBRATIONMACHINE_H_
#define SRC_MACHINEFSM_ROOTFSMMACHINE_CALIBRATIONMACHINE_H_

#include "BaseStateRootMachine.h"

class CalibrationMachine : public BaseStateRootMachine{
public:
	void entry() override;
	void calibration(uint32_t val) override;

	void connectionLost(uint32_t val) override;
	void extEstop(uint32_t val) override;
	void intEstop(uint32_t val) override;
};

#endif /* SRC_MACHINEFSM_ROOTFSMMACHINE_CALIBRATIONMACHINE_H_ */
