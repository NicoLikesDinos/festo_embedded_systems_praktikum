/*
 *  IdleItemHandoverFestoOne.h
 *
 *  Created on: 09.12.2024
 *  Author: Paul
 */

#ifndef SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOONEFSM_ITEMHANDOVERFESTOONEFSMSTATES_IDLEITEMHANDOVERFESTOONE_H_
#define SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOONEFSM_ITEMHANDOVERFESTOONEFSMSTATES_IDLEITEMHANDOVERFESTOONE_H_

#include "BaseStateItemHandoverFestoOne.h"

class IdleItemHandoverFestoOne : public BaseStateItemHandoverFestoOne {
public:
	void printState() override {LOG("[ItemHandoverFestoOne] Idle");};
    // Trigger
    void endBeltMsg(uint32_t val) override;
};

#endif /* SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOONEFSM_ITEMHANDOVERFESTOONEFSMSTATES_IDLEITEMHANDOVERFESTOONE_H_ */
