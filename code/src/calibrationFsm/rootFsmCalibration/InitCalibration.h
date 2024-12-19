/*
 * InitCalibration.h
 *
 *  Created on: 13.12.2024
 *      Author: pfks9
 */

#ifndef SRC_CALIBRATIONFSM_ROOTFSMCALIBRATION_INITCALIBRATION_H_
#define SRC_CALIBRATIONFSM_ROOTFSMCALIBRATION_INITCALIBRATION_H_

#include "BaseStateRootCalibration.h"
#include "../../subFsmCommon/TriggerProcessingState.h"

class InitCalibration: public BaseStateRootCalibration {
public:
	void enterByDefaultEntryPoint()override;
	void leavingState()override;

	void handleDefaultExit(const TriggerProcessingState &processingstate) override;
	void entry()override;
	void exit()override;


    void lightBarrier1(uint32_t val)override;
    void heightSensorSample(uint32_t val)override;
    void lightBarrier2(uint32_t val)override;
    void metal(uint32_t val)override;
    void sortingAnswer(uint32_t val)override;
    void lightBarrier3(uint32_t val)override;
    void lightBarrier4(uint32_t val)override;
    void extLightBarrier3(uint32_t val)override;
    void extLightBarrier1(uint32_t val)override;
    void startShort(uint32_t val)override;
    void timerEvent(uint32_t val)override;
    void syncEvent(uint32_t val)override;
    void intEstop(uint32_t val)override;
    void extEstop(uint32_t val)override;
    void connectionLost(uint32_t val)override;

};

#endif /* SRC_CALIBRATIONFSM_ROOTFSMCALIBRATION_INITCALIBRATION_H_ */
