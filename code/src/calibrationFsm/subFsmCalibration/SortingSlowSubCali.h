/*
 * SortingSlowSubCali.h
 *
 *  Created on: 16.12.2024
 *      Author: pfks9
 */

#ifndef SRC_CALIBRATIONFSM_SUBFSMCALIBRATION_SORTINGSLOWSUBCALI_H_
#define SRC_CALIBRATIONFSM_SUBFSMCALIBRATION_SORTINGSLOWSUBCALI_H_

#include "SubBaseStateCalibration.h"

class SortingSlowSubCali: public SubBaseStateCalibration {
	void entry() override;

	TriggerProcessingState lightBarrier1(uint32_t val) override;
	TriggerProcessingState heightSensorSample(uint32_t val) override;
	TriggerProcessingState lightBarrier2(uint32_t val) override;
	TriggerProcessingState metal(uint32_t val) override;
	TriggerProcessingState lightBarrier4(uint32_t val) override;

	TriggerProcessingState startShort(uint32_t val) override;
};

#endif /* SRC_CALIBRATIONFSM_SUBFSMCALIBRATION_SORTINGSLOWSUBCALI_H_ */
