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
    virtual ~PublishSpeedItemHandoverFestoOne();

    // Trigger
    void estopClear(uint32_t val);
    void resetMachine(uint32_t val);

    void extItemRc(uint32_t val);
    void extSyncBeltCont(uint32_t val);
    void extSyncBeltStop(uint32_t val);
    void extTransferLost(uint32_t val);
};

#endif /* SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOONEFSM_ITEMHANDOVERFESTOONEFSMSTATES_PUBLISHSPEEDITEMHANDOVERFESTOONE_H_ */
