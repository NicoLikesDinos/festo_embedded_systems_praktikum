/*
 * BaseStateItem.h
 *
 *  Created on: 06.12.2024
 *      Author: LH
 */

#ifndef SRC_ITEMFSM_ITEMFSMSTATES_MOVINGTOHS_H_
#define SRC_ITEMFSM_ITEMFSMSTATES_MOVINGTOHS_H_

#include "baseStateItem.h"


class MovingToHS : public BaseStateItem {
public:
    void entry(); //override;
    void exit();// override;
    void heightSensorSample(uint32_t val);// override;
    void timerEvent(uint32_t val);// override;
};

#endif
