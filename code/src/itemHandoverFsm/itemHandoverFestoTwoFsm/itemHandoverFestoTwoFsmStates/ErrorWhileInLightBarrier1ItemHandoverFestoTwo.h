/*
 * ErrorWhileInLightBarrier1ItemHandoverFestoTwo.h
 *
 *  Created on: 11.12.2024
 *      Author: infwfn966
 */

#ifndef SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ITEMHANDOVERFESTOTWOFSMSTATES_ERRORWHILEINLIGHTBARRIER1ITEMHANDOVERFESTOTWO_H_
#define SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ITEMHANDOVERFESTOTWOFSMSTATES_ERRORWHILEINLIGHTBARRIER1ITEMHANDOVERFESTOTWO_H_

#include "BaseStateItemHandoverFestoTwo.h"

class ErrorWhileInLightBarrier1ItemHandoverFestoTwo: public BaseStateItemHandoverFestoTwo {
public:
	void printState() override {LOG("[ItemHandoverFestoTwo] ErrorWhileInLightBarrier1");};

	void lb1(uint32_t val) override;

	void leavingMsg(uint32_t val) override;

	void running(uint32_t val) override;

	void errorClr(uint32_t val) override;
};

#endif /* SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ITEMHANDOVERFESTOTWOFSMSTATES_ERRORWHILEINLIGHTBARRIER1ITEMHANDOVERFESTOTWO_H_ */
