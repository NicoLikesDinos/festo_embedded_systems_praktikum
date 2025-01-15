/*
 * InLightBarrier1ItemHandoverFestoTwo.h
 *
 *  Created on: 11.12.2024
 *      Author: infwfn966
 */

#ifndef SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ITEMHANDOVERFESTOTWOFSMSTATES_INLIGHTBARRIER1ITEMHANDOVERFESTOTWO_H_
#define SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ITEMHANDOVERFESTOTWOFSMSTATES_INLIGHTBARRIER1ITEMHANDOVERFESTOTWO_H_

#include "BaseStateItemHandoverFestoTwo.h"

class InLightBarrier1ItemHandoverFestoTwo: public BaseStateItemHandoverFestoTwo {
public:
	void printState() override {LOG("[ItemHandoverFestoTwo] InLightBarrier1");};

	void lb1(uint32_t val) override;
	void extMtrSpdChange(uint32_t val) override;

	void errorItemLost(uint32_t val) override;
	void errorUnexpectedEvent(uint32_t val) override;
	void errorSwitchedItem(uint32_t val) override;
	void errorSorting(uint32_t val) override;
	void errorStuckItem(uint32_t val) override;
	void errorTooHigh(uint32_t val) override;
	void pause(uint32_t val) override;

	void transitionToErrorWhileInLightBarrier1ItemHandoverFestoTwo(uint32_t val);
};

#endif /* SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ITEMHANDOVERFESTOTWOFSMSTATES_INLIGHTBARRIER1ITEMHANDOVERFESTOTWO_H_ */
