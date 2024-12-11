/*
 *  PseudoEndStateItem.h
 *
 *  Created on: 11.12.2024
 *      Author: LH
 */

#ifndef SRC_ITEMFSM_ITEMFSMSTATES_PSEUDOENDSTATEITEM_H_
#define SRC_ITEMFSM_ITEMFSMSTATES_PSEUDOENDSTATEITEM_H_
#include "baseStateItem.h"

class PseudoEndStateItem: public BaseStateItem {
public:
    bool isPseudoEndState() override {return true;};
};
#endif