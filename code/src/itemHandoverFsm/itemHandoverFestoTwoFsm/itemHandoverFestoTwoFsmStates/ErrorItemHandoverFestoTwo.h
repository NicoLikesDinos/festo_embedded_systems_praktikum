/*
 * ErrorItemHandoverFestoTwo.h
 *
 *  Created on: 11.12.2024
 *      Author: Paul
 */

#include "BaseStateItemHandoverFestoTwo.h"

#ifndef SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ITEMHANDOVERFESTOTWOFSMSTATES_ERRORITEMHANDOVERFESTOTWO_H_
#define SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ITEMHANDOVERFESTOTWOFSMSTATES_ERRORITEMHANDOVERFESTOTWO_H_

class ErrorItemHandoverFestoTwo : public BaseStateItemHandoverFestoTwo {
public:
	void printState() override {LOG("[ItemHandoverFestoTwo] ErrorItem");};

	void errorClr(uint32_t val) override;
	void extItemData(uint32_t val) override;
};

#endif /* SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ITEMHANDOVERFESTOTWOFSMSTATES_ERRORITEMHANDOVERFESTOTWO_H_ */
