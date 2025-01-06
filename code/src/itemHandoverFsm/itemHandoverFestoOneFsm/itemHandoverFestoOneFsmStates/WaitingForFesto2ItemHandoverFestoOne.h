/*
 *  WaitingForFesto2ItemHandoverFestoOne.h
 *
 *  Created on: 11.12.2024
 *  Author: Paul
 */

#ifndef SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOONEFSM_ITEMHANDOVERFESTOONEFSMSTATES_WAITINGFORFESTO2ITEMHANDOVERFESTOONE_H_
#define SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOONEFSM_ITEMHANDOVERFESTOONEFSMSTATES_WAITINGFORFESTO2ITEMHANDOVERFESTOONE_H_

#include "BaseStateItemHandoverFestoOne.h"

class WaitingForFesto2ItemHandoverFestoOne : public BaseStateItemHandoverFestoOne {
public:
    void entry() override;

    void printState() override {LOG("[ItemHandoverFestoOne] WaitingForFesto2");};
    // Trigger
    void estopClear(uint32_t val) override;
    void resetMachine(uint32_t val) override;

    void extSyncBeltCont(uint32_t val) override;
};

#endif /* SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOONEFSM_ITEMHANDOVERFESTOONEFSMSTATES_WAITINGFORFESTO2ITEMHANDOVERFESTOONE_H_ */
