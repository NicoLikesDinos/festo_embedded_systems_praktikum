/*
 * SubPseudoStartStateCalibration.h
 *
 *  Created on: 19.12.2024
 *      Author: pfks9
 */

#ifndef SRC_CALIBRATIONFSM_SUBFSMCALIBRATION_SUBPSEUDOSTARTSTATECALIBRATION_H_
#define SRC_CALIBRATIONFSM_SUBFSMCALIBRATION_SUBPSEUDOSTARTSTATECALIBRATION_H_

#include "SubBaseStateCalibration.h"

class SubPseudoStartStateCalibration: public SubBaseStateCalibration {
public:
	bool isPseudoStartState() override {return true;};
};


#endif /* SRC_CALIBRATIONFSM_SUBFSMCALIBRATION_SUBPSEUDOSTARTSTATECALIBRATION_H_ */
