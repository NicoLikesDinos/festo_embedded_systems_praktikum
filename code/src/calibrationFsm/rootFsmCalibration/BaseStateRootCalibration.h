/*
 * BaseStateRootCalibration.h
 *
 *  Created on: 13.12.2024
 *      Author: pfks9
 */

#ifndef SRC_CALIBRATIONFSM_ROOTFSMCALIBRATION_BASESTATEROOTCALIBRATION_H_
#define SRC_CALIBRATIONFSM_ROOTFSMCALIBRATION_BASESTATEROOTCALIBRATION_H_

#include "../ContextCalibrationData.h"
#include "../ActionsCalibration.h"
#include "../subFsmCalibration/SubBaseStateCalibration.h"

class BaseStateRootCalibration {
protected:
    ContextCalibrationData *data;
    ActionsCalibration *action;
    SubBaseStateCalibration *subStateMachineCalibration;

public:
	//BaseStateRootCalibration();
	virtual ~BaseStateRootCalibration();

	virtual void initSubStateMachines();
	void setData(ContextCalibrationData *data);
	void setAction(ActionsCalibration *action);

	virtual bool isPseudoStartState() {return false;};

	virtual void enterByDefaultEntryPoint(){entry();};

	virtual void leavingState(){exit();};

	virtual void enterViaPseudoStart();

	virtual void handleDefaultExit(const TriggerProcessingState &handled) {};


	virtual void entry(){};
	virtual void exit(){};

    virtual void lightBarrier1(uint32_t val){};
    virtual void heightSensorSample(uint32_t val){};
    virtual void lightBarrier2(uint32_t val){};
    virtual void metal(uint32_t val){};
    virtual void sortingAnswer(uint32_t val){};
    virtual void lightBarrier3(uint32_t val){};
    virtual void lightBarrier4(uint32_t val){};
    virtual void extLightBarrier3(uint32_t val){};
    virtual void extLightBarrier1(uint32_t val){};
    virtual void startShort(uint32_t val){};
    virtual void timerEvent(uint32_t val){};
    virtual void syncEvent(uint32_t val){};
    virtual void intEstop(uint32_t val){};
    virtual void extEstop(uint32_t val){};
    virtual void connectionLost(uint32_t val){};
    virtual void startCalibration(uint32_t val){};



};

#endif /* SRC_CALIBRATIONFSM_ROOTFSMCALIBRATION_BASESTATEROOTCALIBRATION_H_ */
