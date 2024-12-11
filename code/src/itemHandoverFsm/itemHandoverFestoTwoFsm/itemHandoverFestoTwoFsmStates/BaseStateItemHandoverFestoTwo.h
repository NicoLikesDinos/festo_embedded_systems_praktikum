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

class BaseStateItemHandoverFestoTwo {
protected:
    ContextItemHandoverDataFestoTwo *data;
    ActionsItemHandoverFestoTwo *action;

public:
    virtual ~BaseStateItemHandoverFestoTwo();
    void setData(ContextItemHandoverDataFestoTwo *data);
    void setAction(ActionsItemHandoverFestoTwo *action);

    virtual bool isPseudoStartState() {return false;};

    virtual void enterByDefaultEntryPoint(){entry();};
    virtual void enterByDefaultEntryPoint(uint32_t val){entry();};

    virtual void leavingState(){exit();};

    virtual void enterViaPseudoStart();

    // entry/exit-actions
    virtual void entry(){};
    virtual void exit(){};

    // Internal Triggers
    void estopClear(uint32_t val);
    void resetMachine(uint32_t val);
    void leavingMsg(uint32_t val);
    void lb1(uint32_t val);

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

#endif /* SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ITEMHANDOVERFESTOTWOFSMSTATES_BASESTATEITEMHANDOVERFESTOTWO_H_ */
