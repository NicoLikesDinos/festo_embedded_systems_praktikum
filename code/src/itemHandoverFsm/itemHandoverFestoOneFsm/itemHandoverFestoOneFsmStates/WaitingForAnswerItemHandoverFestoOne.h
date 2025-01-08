/*
 *  WaitingForAnswerItemHandoverFestoOne.h
 *
 *  Created on: 09.12.2024
 *  Author: Paul
 */

#ifndef SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOONEFSM_ITEMHANDOVERFESTOONEFSMSTATES_WAITINGFORANSWERITEMHANDOVERFESTOONE_H_
#define SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOONEFSM_ITEMHANDOVERFESTOONEFSMSTATES_WAITINGFORANSWERITEMHANDOVERFESTOONE_H_

#include "BaseStateItemHandoverFestoOne.h"

class WaitingForAnswerItemHandoverFestoOne : public BaseStateItemHandoverFestoOne {
public:
	void printState() override {LOG("[ItemHandoverFestoOne] WaitingForAnswer");};
    // Trigger
	void entry() override;
    void estopClear(uint32_t val) override;
    void resetMachine(uint32_t val) override;

    void extItemAck(uint32_t val) override;
};

#endif /* SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOONEFSM_ITEMHANDOVERFESTOONEFSMSTATES_WAITINGFORANSWERITEMHANDOVERFESTOONE_H_ */
