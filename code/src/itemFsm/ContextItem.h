/*
 * ContextItem.h
 *
 *  Created on: 06.12.2024
 *      Author: LH
 */

#ifndef SRC_ITEMFSM_CONTEXTITEM_H_
#define SRC_ITEMFSM_CONTEXTITEM_H_

#include "itemFsmStates/baseStateItem.h"
#include "ActionsItem.h"
#include "ContextItemData.h"

class ContextItem {
private:
    BaseStateItem *state; // current state of state machine
    ActionsItem *action;
    ContextItemData *data;

public:
    ContextItem(ActionsItem *shared_action, MotorContext *motorContext, uint16_t itemID);
    virtual ~ContextItem();

    void lightBarrier1(uint32_t val);
    void heightSensorSample(uint32_t val);
    void lightBarrier2(uint32_t val);
    void metal(uint32_t val);
    void sortingAnswer(uint32_t val);
    void lightBarrier3(uint32_t val);
    void lightBarrier4(uint32_t val);
    void initItemMsg(uint32_t val);
    void timerEvent(uint32_t val);
    void inSensorTimer(uint32_t val);

};

#endif /* SRC_ITEMFSM_CONTEXTITEM_H_ */
