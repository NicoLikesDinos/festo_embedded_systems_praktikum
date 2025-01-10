/*
 * ActionsMachine.h
 *
 *  Created on: 04.12.2024
 *      Author: pfks9
 */

#ifndef SRC_MACHINEFSM_ACTIONSMACHINE_H_
#define SRC_MACHINEFSM_ACTIONSMACHINE_H_

#include "../Events.h"
#include "../context/SensorContext.h"
#include "../DispatcherClient.h"
#include "../Timer.h"
#include "../context/MotorContext.h"


class ActionsMachine {
protected:
	Timer *m_repeatingTimer;
	MotorContext *m_motorContext;
public:
	SensorContextReferences m_references;
	DispatcherClient *m_handler;

	ActionsMachine(SensorContextReferences references, DispatcherClient *handler, MotorContext *motor);
    virtual ~ActionsMachine();

    virtual void lampsShowWaitingForFirstReset();
    virtual void setRepeatingTimer();
    virtual void stopRepeatingTimer();
    virtual void lampsShowWaitingErrorSolved();
    virtual void lampsShowWaitingResetConinue();
    virtual void lampsShowErrorClr();
    virtual void send(int event, int value = 0);
    virtual void deleteItem(ErrorPayload payload);
    virtual void deleteAllItems();
    virtual void lampsShowCalibrationError();
    virtual void lampsShowCalibrationErrClr();
    virtual void lampsShowConnectionLost();
    virtual void lampsShowSolvedNoReset();
    virtual void lampsShowEstop();
    virtual void setLampsEstopCleared();
    virtual void setLampsCheckSensorsClr();
    virtual void setLampsWaitingEstopReset();
    virtual bool checkErrorSolved(ErrorPayload payload);
    virtual bool allSensorsClear();
    virtual bool checkCalibrationData();
    virtual void setBeltFactor();
    virtual void setLampsWaitingOtherMachineReset();
};

#endif /* SRC_MACHINEFSM_ACTIONSMACHINE_H_ */
