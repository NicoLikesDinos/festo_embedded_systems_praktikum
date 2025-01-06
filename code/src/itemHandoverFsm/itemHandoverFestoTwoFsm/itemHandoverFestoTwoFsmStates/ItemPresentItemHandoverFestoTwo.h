/*
 * ItemPresentItemHandoverFestoTwo.h
 *
 *  Created on: 11.12.2024
 *      Author: infwfn966
 */

#ifndef SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ITEMHANDOVERFESTOTWOFSMSTATES_ITEMPRESENTITEMHANDOVERFESTOTWO_H_
#define SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ITEMHANDOVERFESTOTWOFSMSTATES_ITEMPRESENTITEMHANDOVERFESTOTWO_H_

#include "BaseStateItemHandoverFestoTwo.h"

class ItemPresentItemHandoverFestoTwo: public BaseStateItemHandoverFestoTwo {
public:
	void printState() override {LOG("[ItemHandoverFestoTwo] ItemPresent");};
    // Internal Triggers
    void leavingMsg(uint32_t val) override;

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

    void transitionToErrorState(uint32_t val);
};

#endif /* SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ITEMHANDOVERFESTOTWOFSMSTATES_ITEMPRESENTITEMHANDOVERFESTOTWO_H_ */
