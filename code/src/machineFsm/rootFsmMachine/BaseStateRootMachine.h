/*
 * BaseStateRootMachine.h
 *
 *  Created on: 04.12.2024
 *      Author: pfks9
 */

#ifndef SRC_MACHINEFSM_ROOTFSMMACHINE_BASESTATEROOTMACHINE_H_
#define SRC_MACHINEFSM_ROOTFSMMACHINE_BASESTATEROOTMACHINE_H_

#include <iostream>
#include "../ActionsMachine.h"
#include "../ContextMachineData.h"
#include "../subFsmOperationError/SubBaseStateOperationError.h"
#include "../subFsmEstop/SubBaseStateEstop.h"

class BaseStateRootMachine {
protected:
    ContextMachineData *data;
    ActionsMachine *action;
    SubBaseStateEstop *subStateMachineEstop;
    //SubBaseStateCalibration *subStateMachineCalibration;
    SubBaseStateOperationError *subStateMachineOperationError;

public:
    virtual ~BaseStateRootMachine();

    virtual void initSubStateMachines();
    void setData(ContextMachineData *data);
    void setAction(ActionsMachine *action);

    virtual bool isPseudoStartState() {return false;};

    virtual void enterByDefaultEntryPoint(){entry();};
    virtual void enterByDefaultEntryPoint(uint32_t val){entry();};
    virtual void enterByConEstEntryPoint(){};
    virtual void enterByExternalEstopEntryPoint(){};

    virtual void leavingState(){exit();};

    virtual void enterViaPseudoStart();
    // no enterViaDeepHistory possible here

    virtual void handleDefaultExit(const TriggerProcessingState &handled) {};

    // entry/exit-actions
    virtual void entry(){};
    virtual void exit(){};

    // Trigger
    virtual void startLong(uint32_t val){};
    virtual void startShort(uint32_t val){};
    virtual void errorItemLost(uint32_t val){};
    virtual void errorUnexpectedEvent(uint32_t val){};
    virtual void errorSwitchedItem(uint32_t val){};
    virtual void errorSorting(uint32_t val){};
    virtual void errorStuckItem(uint32_t val){};
    virtual void errorTooHigh(uint32_t val){};
    virtual void stopShort(uint32_t val){};
    virtual void resetLong(uint32_t val){};
    virtual void resetShort(uint32_t val){};
    virtual void connectionLost(uint32_t val){};
    virtual void connectionEst(uint32_t val){};
    virtual void calibration(uint32_t val){};
    virtual void extReset(uint32_t val){};

    virtual void intEstop(uint32_t val){};
    virtual void extEstop(uint32_t val){};
    virtual void extEstopReset(uint32_t val){};

    virtual void timerEvent(uint32_t val){};

};

#endif /* SRC_MACHINEFSM_ROOTFSMMACHINE_BASESTATEROOTMACHINE_H_ */
