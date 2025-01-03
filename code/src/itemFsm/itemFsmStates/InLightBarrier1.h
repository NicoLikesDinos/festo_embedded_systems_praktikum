/*
 * BaseStateItem.h
 *
 *  Created on: 06.12.2024
 *      Author: LH
 */

#ifndef SRC_ITEMFSM_ITEMFSMSTATES_INLIGHTBARRIER1_H_
#define SRC_ITEMFSM_ITEMFSMSTATES_INLIGHTBARRIER1_H_
#include "baseStateItem.h"

class InLightBarrier1 : public BaseStateItem {
public:
    void entry() override;
    void exit() override;
    void lightBarrier1(uint32_t val) override;
    void initItemMsg(uint32_t val) override;
    void inSensorTimer(uint32_t val);
};

#endif
