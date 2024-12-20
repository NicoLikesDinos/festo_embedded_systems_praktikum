/*
 *  PublishSpeedItemHandoverFestoOne.h
 *
 *  Created on: 09.12.2024
 *  Author: Paul
 */

#ifndef SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOONEFSM_ITEMHANDOVERFESTOONEFSMSTATES_PUBLISHSPEEDITEMHANDOVERFESTOONE_H_
#define SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOONEFSM_ITEMHANDOVERFESTOONEFSMSTATES_PUBLISHSPEEDITEMHANDOVERFESTOONE_H_

#include "BaseStateItemHandoverFestoOne.h"

class PublishSpeedItemHandoverFestoOne : public BaseStateItemHandoverFestoOne {
public:
	void printState(){LOG("[ItemHandoverFestoOne] PublishSpeed");};
    // Trigger
	void motorSpeedChange(uint32_t val) override;
    void estopClear(uint32_t val) override;
    void resetMachine(uint32_t val) override;

    void extItemRc(uint32_t val) override;
    void extSyncBeltCont(uint32_t val) override;
    void extSyncBeltStop(uint32_t val) override;
    void extTransferLost(uint32_t val) override;
};

#endif /* SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOONEFSM_ITEMHANDOVERFESTOONEFSMSTATES_PUBLISHSPEEDITEMHANDOVERFESTOONE_H_ */
