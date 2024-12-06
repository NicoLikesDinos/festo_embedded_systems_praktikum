/*
 * ContextItem.cpp
 *
 *  Created on: 06.12.2024
 *      Author: LH
 */

#ifndef SRC_MACHINEFSM_CONTEXTMACHINE_H_
#define SRC_MACHINEFSM_CONTEXTMACHINE_H_

class ContextMachine {
private:
    BaseStateRootMachine *state; // current state of state machine
    ActionsMachine *action;
    ContextMachineData data;
public:
    ContextItem(Actions *shared_action);
    virtual ~ContextItem();

    //events für Calibration fehlt noch
};

#endif /* SRC_MACHINEFSM_CONTEXTMACHINE_H_ */
