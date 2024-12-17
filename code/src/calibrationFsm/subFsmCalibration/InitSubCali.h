/*
 * InitSubCali.h
 *
 *  Created on: 16.12.2024
 *      Author: pfks9
 */

#ifndef SRC_CALIBRATIONFSM_SUBFSMCALIBRATION_INITSUBCALI_H_
#define SRC_CALIBRATIONFSM_SUBFSMCALIBRATION_INITSUBCALI_H_

#include "SubBaseStateCalibration.h"

class InitSubCali: public SubBaseStateCalibration {
	void entry() override;


	TriggerProcessingState startShort(uint32_t val) override;


};

#endif /* SRC_CALIBRATIONFSM_SUBFSMCALIBRATION_INITSUBCALI_H_ */
