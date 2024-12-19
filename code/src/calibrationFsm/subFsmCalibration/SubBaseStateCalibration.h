/*
 * SubBaseStateCalibration.h
 *
 *  Created on: 13.12.2024
 *      Author: pfks9
 */

#ifndef SRC_CALIBRATIONFSM_SUBFSMCALIBRATION_SUBBASESTATECALIBRATION_H_
#define SRC_CALIBRATIONFSM_SUBFSMCALIBRATION_SUBBASESTATECALIBRATION_H_

#include "../../global.h"
#include "../ContextCalibrationData.h"
#include "../ActionsCalibration.h"
#include "../../subFsmCommon/TriggerProcessingState.h"

class SubBaseStateCalibration {
protected:
	ContextCalibrationData *data;
	ActionsCalibration *action;
public:
	SubBaseStateCalibration();
	virtual ~SubBaseStateCalibration();

    virtual void initSubStateMachines(){};
    void setData(ContextCalibrationData *data){this->data = data;};
    void setAction(ActionsCalibration *action){this->action = action;};

    virtual bool isPseudoStartState(){return false;};
    virtual bool isPseudoEndState(){return false;};

    virtual void leavingState(){exit();};

    virtual void enterByDefaultEntryPoint(){entry();};
    virtual void enterViaPseudoStart();

    virtual void entry(){};
    virtual void exit(){};

    virtual TriggerProcessingState lightBarrier1(uint32_t val){return TriggerProcessingState::pending;};
    virtual TriggerProcessingState heightSensorSample(uint32_t val){return TriggerProcessingState::pending;};
    virtual TriggerProcessingState lightBarrier2(uint32_t val){return TriggerProcessingState::pending;};
    virtual TriggerProcessingState metal(uint32_t val){return TriggerProcessingState::pending;};
    virtual TriggerProcessingState sortingAnswer(uint32_t val){return TriggerProcessingState::pending;};
    virtual TriggerProcessingState lightBarrier3(uint32_t val){return TriggerProcessingState::pending;};
    virtual TriggerProcessingState lightBarrier4(uint32_t val){return TriggerProcessingState::pending;};
    virtual TriggerProcessingState extLightBarrier3(uint32_t val){return TriggerProcessingState::pending;};
    virtual TriggerProcessingState extLightBarrier1(uint32_t val){return TriggerProcessingState::pending;};
    virtual TriggerProcessingState startShort(uint32_t val){return TriggerProcessingState::pending;};
    virtual TriggerProcessingState timerEvent(uint32_t val){return TriggerProcessingState::pending;};
    virtual TriggerProcessingState syncEvent(uint32_t val){return TriggerProcessingState::pending;};
    virtual TriggerProcessingState intEstop(uint32_t val){return TriggerProcessingState::pending;};
    virtual TriggerProcessingState extEstop(uint32_t val){return TriggerProcessingState::pending;};
    virtual TriggerProcessingState connectionLost(uint32_t val){return TriggerProcessingState::pending;};
};

#endif /* SRC_CALIBRATIONFSM_SUBFSMCALIBRATION_SUBBASESTATECALIBRATION_H_ */
