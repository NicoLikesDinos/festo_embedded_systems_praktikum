/*
 * WaitingErrorAndItemToAnswerItemHandoverFestoTwo.h
 *
 *  Created on: 11.12.2024
 *      Author: infwfn966
 */

#ifndef SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ITEMHANDOVERFESTOTWOFSMSTATES_WAITINGERRORANDITEMTOANSWERITEMHANDOVERFESTOTWO_H_
#define SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ITEMHANDOVERFESTOTWOFSMSTATES_WAITINGERRORANDITEMTOANSWERITEMHANDOVERFESTOTWO_H_

#include "BaseStateItemHandoverFestoTwo.h"

class WaitingErrorAndItemToAnswerItemHandoverFestoTwo: public BaseStateItemHandoverFestoTwo {
public:
	void printState() override {LOG("[ItemHandoverFestoTwo] WaitingErrorAndItemToAnswer");};

	void leavingMsg(uint32_t val) override;
	void errorClr(uint32_t val) override;
};

#endif /* SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ITEMHANDOVERFESTOTWOFSMSTATES_WAITINGERRORANDITEMTOANSWERITEMHANDOVERFESTOTWO_H_ */
