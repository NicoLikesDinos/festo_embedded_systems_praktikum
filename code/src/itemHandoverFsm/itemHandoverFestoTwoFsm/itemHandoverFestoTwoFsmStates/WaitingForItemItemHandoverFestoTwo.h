/*
 * WaitingForItemItemHandoverFestoTwo.h
 *
 *  Created on: 11.12.2024
 *      Author: infwfn966
 */

#ifndef SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ITEMHANDOVERFESTOTWOFSMSTATES_WAITINGFORITEMITEMHANDOVERFESTOTWO_H_
#define SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ITEMHANDOVERFESTOTWOFSMSTATES_WAITINGFORITEMITEMHANDOVERFESTOTWO_H_

#include "BaseStateItemHandoverFestoTwo.h"

class WaitingForItemItemHandoverFestoTwo: public BaseStateItemHandoverFestoTwo {
public:
	void printState() override {LOG("[ItemHandoverFestoTwo] WaitingForItem");};

	void entry() override;
	void exit() override;

	void timerEvent(uint32_t val) override;
	void lb1(uint32_t val) override;
	void extMtrSpdChange(uint32_t val) override;

	void errorValidateDistance(uint32_t val) override;
	void errorUnexpectedEvent(uint32_t val) override;
	void errorSwitchedItem(uint32_t val) override;
	void errorSorting(uint32_t val) override;
	void errorStuckItem(uint32_t val) override;
	void errorTooHigh(uint32_t val) override;
	void pause(uint32_t val) override;

	void transitionToWaitingForErrorClrWhileTransferItemHandoverFestoTwo(uint32_t val);
};

#endif /* SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ITEMHANDOVERFESTOTWOFSMSTATES_WAITINGFORITEMITEMHANDOVERFESTOTWO_H_ */
