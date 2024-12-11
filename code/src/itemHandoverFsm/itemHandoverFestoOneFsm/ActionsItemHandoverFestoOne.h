/*
 * ActionsItemHandoverFestoOne.h
 *
 *  Created on: 08.12.2024
 *      Author: Paul
 */

#ifndef SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOONEFSM_ACTIONSITEMHANDOVERFESTOONE_H_
#define SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOONEFSM_ACTIONSITEMHANDOVERFESTOONE_H_

#include "../../Events.h"
#include "../../DispatcherClient.h"

class ItemHandoverFestoOneFsmHandler;

class ActionsItemHandoverFestoOne {
public:
	ActionsItemHandoverFestoOne(ItemHandoverFestoOneFsmHandler *handler);
    virtual ~ActionsItemHandoverFestoOne();
    virtual void send(int type, int value = 0);

private:
    DispatcherClient *m_fsmHandler;
};

#endif /* SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOONEFSM_ACTIONSITEMHANDOVERFESTOONE_H_ */
