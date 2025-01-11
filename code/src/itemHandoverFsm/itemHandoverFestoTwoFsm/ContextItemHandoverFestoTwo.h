/*
 *  ContextItemHandoverFestoTwo.h
 *
 *  Created on: 08.12.2024
 *  Author: Paul
 */

#ifndef SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_CONTEXTITEMHANDOVERFESTOTWO_H_
#define SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_CONTEXTITEMHANDOVERFESTOTWO_H_

#include <iostream>
#include "itemHandoverFestoTwoFsmStates/BaseStateItemHandoverFestoTwo.h"
#include "ActionsItemHandoverFestoTwo.h"
#include "ContextItemHandoverDataFestoTwo.h"

class ContextItemHandoverFestoTwo {
private:
    BaseStateItemHandoverFestoTwo *state; // current state of state machine
    ActionsItemHandoverFestoTwo *action;
    ContextItemHandoverDataFestoTwo data;
public:
    ContextItemHandoverFestoTwo(ActionsItemHandoverFestoTwo *shared_action);
    virtual ~ContextItemHandoverFestoTwo();

    // Internal Triggers
    void timerEvent(uint32_t val);
    void estopClear(uint32_t val);
    void resetMachine(uint32_t val);
    void leavingMsg(uint32_t val);
    void lb1(uint32_t val);
    void running(uint32_t val);
    void pause(uint32_t val);

    // External Triggers
    void extMtrSpdChange(uint32_t val);
    void extItemData(uint32_t val);

    // Error Triggers
    void errorClr(uint32_t val);
    void errorValidateDistance(uint32_t val);
    void errorItemLost(uint32_t val);
    void errorUnexpectedEvent(uint32_t val);
    void errorSwitchedItem(uint32_t val);
    void errorSorting(uint32_t val);
    void errorStuckItem(uint32_t val);
    void errorTooHigh(uint32_t val);
};

#endif /* SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_CONTEXTITEMHANDOVERFESTOTWO_H_ */
