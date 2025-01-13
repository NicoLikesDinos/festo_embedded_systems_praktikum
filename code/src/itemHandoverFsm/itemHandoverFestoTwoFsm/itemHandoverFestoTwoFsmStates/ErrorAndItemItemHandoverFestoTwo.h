/*
 * ErrorAndItemItemHandoverFestoTwo.h
 *
 *  Created on: 11.12.2024
 *      Author: infwfn966
 */

#ifndef SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ITEMHANDOVERFESTOTWOFSMSTATES_ERRORANDITEMITEMHANDOVERFESTOTWO_H_
#define SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ITEMHANDOVERFESTOTWOFSMSTATES_ERRORANDITEMITEMHANDOVERFESTOTWO_H_

#include "BaseStateItemHandoverFestoTwo.h"

class ErrorAndItemItemHandoverFestoTwo: public BaseStateItemHandoverFestoTwo {
public:
	void printState() override {LOG("[ItemHandoverFestoTwo] ErrorAndItem");};
	// External Triggers
	void leavingMsg(uint32_t val) override;
	void extItemData(uint32_t val) override;
	void errorClr(uint32_t val) override;
};

#endif /* SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ITEMHANDOVERFESTOTWOFSMSTATES_ERRORANDITEMITEMHANDOVERFESTOTWO_H_ */
