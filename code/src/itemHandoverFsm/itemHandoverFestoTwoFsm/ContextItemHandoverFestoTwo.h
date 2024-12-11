/*
 *  ContextItemHandoverFestoOne.h
 *
 *  Created on: 08.12.2024
 *  Author: Paul
 */

#ifndef SRC_ITEMHANDOVERFSM_CONTEXTITEMHANDOVERFESTOONE_H_
#define SRC_ITEMHANDOVERFSM_CONTEXTITEMHANDOVERFESTOONE_H_

#include <iostream>
//#include "../itemHandoverFestoOneFsmStates/BaseStateItemHandoverFestoOne.h"
#include "../itemHandoverFestoOneFsm/itemHandoverFestoOneFsmStates/BaseStateItemHandoverFestoOne.h"
#include "ActionsItemHandoverFestoTwo.h"
#include "ContextItemHandoverDataFestoTwo.h"

class ContextItemHandoverFestoOne {
private:
    BaseStateItemHandoverFestoOne *state; // current state of state machine
    ActionsItemHandoverFestoOne *action;
    ContextItemHandoverDataFestoOne data;
public:
    ContextItemHandoverFestoOne(ActionsItemHandoverFestoOne *shared_action);
    virtual ~ContextItemHandoverFestoOne();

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

#endif /* SRC_ITEMHANDOVERFSM_CONTEXTITEMHANDOVERFESTOONE_H_ */
