/*
 * PseudoStartStateRootCalibration.h
 *
 *  Created on: 13.12.2024
 *      Author: pfks9
 */

#ifndef SRC_CALIBRATIONFSM_ROOTFSMCALIBRATION_PSEUDOSTARTSTATEROOTCALIBRATION_H_
#define SRC_CALIBRATIONFSM_ROOTFSMCALIBRATION_PSEUDOSTARTSTATEROOTCALIBRATION_H_

#include "BaseStateRootCalibration.h"

class PseudoStartStateRootCalibration: public BaseStateRootCalibration {
public:
	bool isPseudoStartState() override;
};

#endif /* SRC_CALIBRATIONFSM_ROOTFSMCALIBRATION_PSEUDOSTARTSTATEROOTCALIBRATION_H_ */
