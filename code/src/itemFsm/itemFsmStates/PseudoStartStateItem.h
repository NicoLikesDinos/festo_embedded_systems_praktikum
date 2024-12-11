/*
 *  PseudoStartStateItem.h
 *
 *  Created on: 07.12.2024
 *      Author: LH
 */

#ifndef SRC_ITEMFSM_ITEMFSMSTATES_PSEUDOSTARTSTATEITEM_H_
#define SRC_ITEMFSM_ITEMFSMSTATES_PSEUDOSTARTSTATEITEM_H_
#include "baseStateItem.h"

class PseudoStartStateItem : public BaseStateItem {
public:
    bool isPseudoStartState() override {return true;};

};

#endif
