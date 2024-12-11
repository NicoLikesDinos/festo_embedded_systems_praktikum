/*
 * MovingToJunction.h
 *
 *  Created on: 06.12.2024
 *      Author: LH
 */

#ifndef SRC_ITEMFSM_ITEMFSMSTATES_MOVINGTOJUNCTION_H_
#define SRC_ITEMFSM_ITEMFSMSTATES_MOVINGTOJUNCTION_H_
#include "baseStateItem.h"

class MovingToJunction : public BaseStateItem {
public:
    void entry() override;
    void exit() override;
    void lightBarrier2(uint32_t val) override;
    void metal(uint32_t val) override;
    void timerEvent(uint32_t val) override;
};

#endif
