/*
 * ContextCalibration.h
 *
 *  Created on: 13.12.2024
 *      Author: pfks9
 */

#ifndef SRC_CALIBRATIONFSM_CONTEXTCALIBRATION_H_
#define SRC_CALIBRATIONFSM_CONTEXTCALIBRATION_H_

#include "ActionsCalibration.h"
#include "ContextCalibrationData.h"
#include "rootFsmCalibration/BaseStateRootCalibration.h"
#include "rootFsmCalibration/PseudoStartStateRootCalibration.h"

class ContextCalibration {
private:
	BaseStateRootCalibration *state;
	ActionsCalibration *action;
	ContextCalibrationData data;
public:
	ContextCalibration(ActionsCalibration *shared_action);
	virtual ~ContextCalibration();

    void lightBarrier1(uint32_t val);
    void heightSensorSample(uint32_t val);
    void lightBarrier2(uint32_t val);
    void metal(uint32_t val);
    void sortingAnswer(uint32_t val);//kann irgendwann noch raus
    void lightBarrier3(uint32_t val);
    void lightBarrier4(uint32_t val);
    void extLightBarrier3(uint32_t val);
    void extLightBarrier1(uint32_t val);

    void startShort(uint32_t val);
    void timerEvent(uint32_t val);
    void syncEvent(uint32_t val);

    void intEstop(uint32_t val);
    void extEstop(uint32_t val);
    void connectionLost(uint32_t val);
    void startCalibration(uint32_t val);

};

#endif /* SRC_CALIBRATIONFSM_CONTEXTCALIBRATION_H_ */
