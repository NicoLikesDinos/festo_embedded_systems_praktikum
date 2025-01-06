/*
 * WaitingForItemGoneToAnswerItemHandoverFestoTwo.h
 *
 *  Created on: 11.12.2024
 *      Author: infwfn966
 */

#ifndef SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ITEMHANDOVERFESTOTWOFSMSTATES_WAITINGFORITEMGONETOANSWERITEMHANDOVERFESTOTWO_H_
#define SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ITEMHANDOVERFESTOTWOFSMSTATES_WAITINGFORITEMGONETOANSWERITEMHANDOVERFESTOTWO_H_

#include "BaseStateItemHandoverFestoTwo.h"

class WaitingForItemGoneToAnswerItemHandoverFestoTwo: public BaseStateItemHandoverFestoTwo {
private:
	void transitionToErrorState(uint32_t val);

public:
	void printState() override {LOG("[ItemHandoverFestoTwo] WaitingForItemGoneToAnswer");};

	void leavingMsg(uint32_t val) override;

    // Error Triggers
    void errorValidateDistance(uint32_t val) override;
    void errorItemLost(uint32_t val) override;
    void errorUnexpectedEvent(uint32_t val) override;
    void errorSwitchedItem(uint32_t val) override;
    void errorSorting(uint32_t val) override;
    void errorStuckItem(uint32_t val) override;
    void errorTooHigh(uint32_t val) override;
};

#endif /* SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ITEMHANDOVERFESTOTWOFSMSTATES_WAITINGFORITEMGONETOANSWERITEMHANDOVERFESTOTWO_H_ */
