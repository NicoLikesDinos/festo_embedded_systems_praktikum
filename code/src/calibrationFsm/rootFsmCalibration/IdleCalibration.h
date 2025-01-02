/*
 * IdleCalibration.h
 *
 *  Created on: 19.12.2024
 *      Author: pfks9
 */

#ifndef SRC_CALIBRATIONFSM_ROOTFSMCALIBRATION_IDLECALIBRATION_H_
#define SRC_CALIBRATIONFSM_ROOTFSMCALIBRATION_IDLECALIBRATION_H_

#include "BaseStateRootCalibration.h"

class IdleCalibration: public BaseStateRootCalibration {
public:
	void entry() override;
	void startCalibration(uint32_t val) override;

};

#endif /* SRC_CALIBRATIONFSM_ROOTFSMCALIBRATION_IDLECALIBRATION_H_ */
