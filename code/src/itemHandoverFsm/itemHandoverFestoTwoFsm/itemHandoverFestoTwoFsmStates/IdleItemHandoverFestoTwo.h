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
	void printState() override {LOG("[ItemHandoverFestoTwo] IdleItem");};
    // External Triggers
    void extItemData(uint32_t val) override;

    // Error Triggers
    void errorValidateDistance(uint32_t val) override;
    void errorItemLost(uint32_t val) override;
    void errorUnexpectedEvent(uint32_t val) override;
    void errorSwitchedItem(uint32_t val) override;
    void errorSorting(uint32_t val) override;
    void errorStuckItem(uint32_t val) override;
    void errorTooHigh(uint32_t val) override;
};

#endif /* SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ITEMHANDOVERFESTOTWOFSMSTATES_IDLEITEMHANDOVERFESTOTWO_H_ */
