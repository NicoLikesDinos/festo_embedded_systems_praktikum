/*
 * IdleItemHandoverFestoTwo.h
 *
 *  Created on: 11.12.2024
 *      Author: Paul
 */

#include "BaseStateItemHandoverFestoTwo.h"

#ifndef SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ITEMHANDOVERFESTOTWOFSMSTATES_IDLEITEMHANDOVERFESTOTWO_H_
#define SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ITEMHANDOVERFESTOTWOFSMSTATES_IDLEITEMHANDOVERFESTOTWO_H_

class IdleItemHandoverFestoTwo : public BaseStateItemHandoverFestoTwo {
private:
	void transitionToErrorState(uint32_t val);

public:
	virtual ~IdleItemHandoverFestoTwo();

    // External Triggers
    void extItemData(uint32_t val);

    // Error Triggers
    void errorValidateDistance(uint32_t val);
    void errorItemLost(uint32_t val);
    void errorUnexpectedEvent(uint32_t val);
    void errorSwitchedItem(uint32_t val);
    void errorSorting(uint32_t val);
    void errorStuckItem(uint32_t val);
    void errorTooHigh(uint32_t val);
};

#endif /* SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ITEMHANDOVERFESTOTWOFSMSTATES_IDLEITEMHANDOVERFESTOTWO_H_ */
