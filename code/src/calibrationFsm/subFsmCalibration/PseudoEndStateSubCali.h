/*
 * PseudoEndStateSubCali.h
 *
 *  Created on: 17.12.2024
 *      Author: pfks9
 */

#ifndef SRC_CALIBRATIONFSM_SUBFSMCALIBRATION_PSEUDOENDSTATESUBCALI_H_
#define SRC_CALIBRATIONFSM_SUBFSMCALIBRATION_PSEUDOENDSTATESUBCALI_H_

class PseudoEndStateSubCali: public SubBaseStateCalibration {
public:
	bool isPseudoEndState() override {return true;};
};




#endif /* SRC_CALIBRATIONFSM_SUBFSMCALIBRATION_PSEUDOENDSTATESUBCALI_H_ */
