/*
 * ContextMachine.h
 *
 *  Created on: 04.12.2024
 *      Author: philipp
 */

#ifndef SRC_MACHINEFSM_CONTEXTMACHINE_H_
#define SRC_MACHINEFSM_CONTEXTMACHINE_H_

#include <iostream>
#include "ActionsMachine.h"
#include "ContextMachineData.h"
#include "rootFsmMachine/BaseStateRootMachine.h"
#include "rootFsmMachine/PseudoStartStateRootMachine.h"

class ContextMachine {
private:
    BaseStateRootMachine *state; // current state of state machine
    ActionsMachine *action;
    ContextMachineData data;
public:
    ContextMachine(ActionsMachine *shared_action);
    virtual ~ContextMachine();

    void startLong(uint32_t val);
    void startShort(uint32_t val);
    void errorItemLost(uint32_t val);
    void errorUnexpectedEvent(uint32_t val);
    void errorSwitchedItem(uint32_t val);
    void errorSorting(uint32_t val);
    void errorStuckItem(uint32_t val);
    void errorTooHigh(uint32_t val);
    void stopShort(uint32_t val);
    void resetLong(uint32_t val);
    void resetShort(uint32_t val);
    void connectionLost(uint32_t val);
    void connectionEst(uint32_t val);
    void calibration(uint32_t val);
    void extReset(uint32_t val);

    void intEstop(uint32_t val);
    void extEstop(uint32_t val);
    void extEstopReset(uint32_t val);

    void timerEvent(uint32_t val);

    //events für Calibration fehlt noch
};

#endif /* SRC_MACHINEFSM_CONTEXTMACHINE_H_ */
