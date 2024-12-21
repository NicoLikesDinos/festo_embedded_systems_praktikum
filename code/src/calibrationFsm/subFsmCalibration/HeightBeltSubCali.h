/*
 * HeightBeltSubCali.h
 *
 *  Created on: 16.12.2024
 *      Author: pfks9
 */

#ifndef SRC_CALIBRATIONFSM_SUBFSMCALIBRATION_HEIGHTBELTSUBCALI_H_
#define SRC_CALIBRATIONFSM_SUBFSMCALIBRATION_HEIGHTBELTSUBCALI_H_

#include "SubBaseStateCalibration.h"

class HeightBeltSubCali: public SubBaseStateCalibration {
	void entry() override;

	TriggerProcessingState startShort(uint32_t val) override;

	TriggerProcessingState heightSensorSample(uint32_t val) override;
};

#endif /* SRC_CALIBRATIONFSM_SUBFSMCALIBRATION_HEIGHTBELTSUBCALI_H_ */
