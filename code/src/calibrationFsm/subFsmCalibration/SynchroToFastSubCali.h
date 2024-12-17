/*
 * SynchroToFastSubCali.h
 *
 *  Created on: 16.12.2024
 *      Author: pfks9
 */

#ifndef SRC_CALIBRATIONFSM_SUBFSMCALIBRATION_SYNCHROTOFASTSUBCALI_H_
#define SRC_CALIBRATIONFSM_SUBFSMCALIBRATION_SYNCHROTOFASTSUBCALI_H_

#include "SubBaseStateCalibration.h"

class SynchroToFastSubCali: public SubBaseStateCalibration {
	void entry() override;

	void exit() override;

	TriggerProcessingState timerEvent(uint32_t val) override;

	TriggerProcessingState syncEvent(uint32_t val) override;

};

#endif /* SRC_CALIBRATIONFSM_SUBFSMCALIBRATION_SYNCHROTOFASTSUBCALI_H_ */
