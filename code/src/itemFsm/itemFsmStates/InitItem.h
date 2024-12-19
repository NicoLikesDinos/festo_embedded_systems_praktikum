/*
 * BaseStateItem.h
 *
 *  Created on: 06.12.2024
 *      Author: LH
 */

#ifndef SRC_ITEMFSM_ITEMFSMSTATES_INITITEM_H_
#define SRC_ITEMFSM_ITEMFSMSTATES_INITITEM_H_
#include "baseStateItem.h"

class InitItem : public BaseStateItem {
public:
    void entry() override;
    void lightBarrier1(uint32_t val) override;
    void initItemMsg(uint32_t val) override;
};

#endif
