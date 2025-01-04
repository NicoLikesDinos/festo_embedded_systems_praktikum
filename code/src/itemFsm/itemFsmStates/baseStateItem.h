/*
 * BaseStateItem.h
 *
 *  Created on: 06.12.2024
 *      Author: LH
 */

#ifndef SRC_ITEMFSM_ITEMFSMSTATES_BASESTATEITEM_H_
#define SRC_ITEMFSM_ITEMFSMSTATES_BASESTATEITEM_H_

#include "../ContextItemData.h"
#include "../ActionsItem.h"
#include "../../global.h"
#include "../../util.h"
#include <iostream>

class BaseStateItem {

protected:
    ContextItemData *data;
    ActionsItem *action;

public:
    virtual ~BaseStateItem();

    void setData(ContextItemData *data);
    void setAction(ActionsItem *action);

    virtual bool isPseudoStartState() {return false;};

    virtual void enterByDefaultEntryPoint(){entry();};

    virtual void leavingState(){exit();};

    virtual void enterViaPseudoStart();

    virtual bool isPseudoEndState() {return false;};
    // no enterViaDeepHistory possible here

    //no DefaultExit needed here
    //virtual void handleDefaultExit(const TriggerProcessingState &handled) {};

    // entry/exit-actions
    virtual void entry(){};
    virtual void exit(){};

    // Trigger
    virtual void lightBarrier1(uint32_t val){};
    virtual void heightSensorSample(uint32_t val){};
    virtual void lightBarrier2(uint32_t val){};
    virtual void metal(uint32_t val){};
    virtual void sortingAnswer(uint32_t val){};
    virtual void lightBarrier3(uint32_t val){};
    virtual void lightBarrier4(uint32_t val){};
    virtual void initItemMsg(uint32_t val){};
    virtual void timerEvent(uint32_t val){};
    virtual void inSensorTimer(uint32_t val){};

};

#endif
