/*
 *  Sorting.h
 *
 *  Created on: 06.12.2024
 *      Author: LH
 */

#ifndef SRC_ITEMFSM_ITEMFSMSTATES_SORTING_H_
#define SRC_ITEMFSM_ITEMFSMSTATES_SORTING_H_

#include "baseStateItem.h"
class Sorting : public BaseStateItem {
public:
    void entry() override;
    void sortingAnswer(uint32_t val) override;
    void timerEvent(uint32_t val) override;
};

#endif
