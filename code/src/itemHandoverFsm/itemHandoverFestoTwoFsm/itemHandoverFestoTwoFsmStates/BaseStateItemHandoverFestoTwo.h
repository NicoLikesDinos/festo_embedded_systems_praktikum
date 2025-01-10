/*
 *  BaseStateItemHandoverFestoTwo.h
 *
 *  Created on: 09.12.2024
 *  Author: Paul
 */

#ifndef SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ITEMHANDOVERFESTOTWOFSMSTATES_BASESTATEITEMHANDOVERFESTOTWO_H_
#define SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ITEMHANDOVERFESTOTWOFSMSTATES_BASESTATEITEMHANDOVERFESTOTWO_H_

#include <iostream>
#include "../ActionsItemHandoverFestoTwo.h"
#include "../ContextItemHandoverDataFestoTwo.h"
#include "../../../context/MotorContext.h"
#include "../../../util.h"

class BaseStateItemHandoverFestoTwo {
protected:
    ContextItemHandoverDataFestoTwo *data;
    ActionsItemHandoverFestoTwo *action;

public:
    virtual ~BaseStateItemHandoverFestoTwo();
    void setData(ContextItemHandoverDataFestoTwo *data);
    void setAction(ActionsItemHandoverFestoTwo *action);

    virtual bool isPseudoStartState() {return false;};

    virtual void printState(){LOG("[ItemHandoverFestoTwo] BaseState");};

    virtual void enterByDefaultEntryPoint(){entry();printState();};
    virtual void enterByDefaultEntryPoint(uint32_t val){entry();printState();};

    virtual void leavingState(){exit();};

    virtual void enterViaPseudoStart();

    // same behavior for all states
    virtual void estopClear(uint32_t val);
    virtual void resetMachine(uint32_t val);
    virtual void running(uint32_t val);
    virtual void pause(uint32_t val);

    // entry/exit-actions
    virtual void entry(){};
    virtual void exit(){};

    // Internal Triggers
    virtual void timerEvent(uint32_t val){};
    virtual void leavingMsg(uint32_t val){};
    virtual void lb1(uint32_t val){};

    // External Triggers
    virtual void extMtrSpdChange(uint32_t val){};
    virtual void extItemData(uint32_t val){};

    // Error Triggers
    virtual void errorClr(uint32_t val){};
    virtual void errorValidateDistance(uint32_t val){};
    virtual void errorItemLost(uint32_t val){};
    virtual void errorUnexpectedEvent(uint32_t val){};
    virtual void errorSwitchedItem(uint32_t val){};
    virtual void errorSorting(uint32_t val){};
    virtual void errorStuckItem(uint32_t val){};
    virtual void errorTooHigh(uint32_t val){};
};

#endif /* SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ITEMHANDOVERFESTOTWOFSMSTATES_BASESTATEITEMHANDOVERFESTOTWO_H_ */
