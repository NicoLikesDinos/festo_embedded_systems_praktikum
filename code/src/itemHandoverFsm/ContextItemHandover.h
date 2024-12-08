/*
 *  ContextItemHandover.h
 *
 *  Created on: 08.12.2024
 *      Author: Paul
 */

#ifndef SRC_ITEMHANDOVERFSM_CONTEXTITEMHANDOVER_H_
#define SRC_ITEMHANDOVERFSM_CONTEXTITEMHANDOVER_H_

#include <iostream>
#include "./itemHandoverFsmStates/BaseStateItemHandover.h"
#include "ActionsItemHandover.h"
#include "ContextItemHandoverData.h"

class ContextItemHandover {
private:
    BaseStateItemHandover *state; // current state of state machine
    ActionsItemHandover *action;
    ContextItemHandoverData data;
public:
    ContextItemHandover(Actions *shared_action);
    virtual ~ContextItemHandover();

    void endBeltMsg(uint32_t val);
    void extItemAck(uint32_t val);
    void extItemRc(uint32_t val);
    void extSyncBeltCont(uint32_t val);
    void extSyncBeltStop(uint32_t val);
    void extTransferLost(uint32_t val);
};

#endif /* SRC_ITEMHANDOVERFSM_CONTEXTITEMHANDOVER_H_ */
