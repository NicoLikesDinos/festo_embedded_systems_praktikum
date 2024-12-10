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
#include "../../../MotorContext.h"

class BaseStateItemHandoverFestoOne {
protected:
    ContextItemHandoverDataFestoOne *data;
    ActionsItemHandoverFestoOne *action;

public:
    virtual ~BaseStateItemHandoverFestoOne();
    MotorContext::BeltSpeed::UNREGISER;
    void setData(ContextItemHandoverDataFestoOne *data);
    void setAction(ActionsItemHandoverFestoOne *action);

    virtual bool isPseudoStartState() {return false;};

    virtual void enterByDefaultEntryPoint(){entry();};
    virtual void enterByDefaultEntryPoint(uint32_t val){entry();};

    virtual void leavingState(){exit();};

    virtual void enterViaPseudoStart();
    // no enterViaDeepHistory possible here

    //virtual void handleDefaultExit(const TriggerProcessingState &handled) {};

    // entry/exit-actions
    virtual void entry(){};
    virtual void exit(){};

    // Trigger
    void endBeltMsg(uint32_t val);
    void estopClear(uint32_t val);
    void resetMachine(uint32_t val);
    void motorSpeedChange(uint32_t val);

    void extItemAck(uint32_t val);
    void extItemRc(uint32_t val);
    void extSyncBeltCont(uint32_t val);
    void extSyncBeltStop(uint32_t val);
    void extTransferLost(uint32_t val);
};

#endif /* SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOONEFSM_ITEMHANDOVERFESTOONEFSMSTATES_BASESTATEITEMHANDOVERFESTOONE_H_ */
