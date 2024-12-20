/*
 *  BaseStateItemHandoverFestoOne.h
 *
 *  Created on: 09.12.2024
 *  Author: Paul
 */

#ifndef SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOONEFSM_ITEMHANDOVERFESTOONEFSMSTATES_BASESTATEITEMHANDOVERFESTOONE_H_
#define SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOONEFSM_ITEMHANDOVERFESTOONEFSMSTATES_BASESTATEITEMHANDOVERFESTOONE_H_

#include <iostream>
#include "../ActionsItemHandoverFestoOne.h"
#include "../ContextItemHandoverDataFestoOne.h"
#include "../../../context/MotorContext.h"
#include "../../../util.h"


class BaseStateItemHandoverFestoOne {
protected:
    ContextItemHandoverDataFestoOne *data;
    ActionsItemHandoverFestoOne *action;

public:
    virtual ~BaseStateItemHandoverFestoOne();
    void setData(ContextItemHandoverDataFestoOne *data);
    void setAction(ActionsItemHandoverFestoOne *action);

    virtual void printState(){LOG("[ItemHandoverFestoOne] BaseState");};

    virtual bool isPseudoStartState() {return false;};

    virtual void enterByDefaultEntryPoint(){entry();printState();};
    virtual void enterByDefaultEntryPoint(uint32_t val){entry();printState();};

    virtual void leavingState(){exit();};

    virtual void enterViaPseudoStart();
    // no enterViaDeepHistory possible here

    //virtual void handleDefaultExit(const TriggerProcessingState &handled) {};

    // entry/exit-actions
    virtual void entry(){};
    virtual void exit(){};

    // Trigger
    virtual void endBeltMsg(uint32_t val){};
    virtual void estopClear(uint32_t val){};
    virtual void resetMachine(uint32_t val){};
    virtual void motorSpeedChange(uint32_t val){};

    virtual void extItemAck(uint32_t val){};
    virtual void extItemRc(uint32_t val){};
    virtual void extSyncBeltCont(uint32_t val){};
    virtual void extSyncBeltStop(uint32_t val){};
    virtual void extTransferLost(uint32_t val){};
};

#endif /* SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOONEFSM_ITEMHANDOVERFESTOONEFSMSTATES_BASESTATEITEMHANDOVERFESTOONE_H_ */
