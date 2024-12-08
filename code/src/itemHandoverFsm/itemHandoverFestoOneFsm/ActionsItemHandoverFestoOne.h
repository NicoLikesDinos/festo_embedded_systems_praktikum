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

class ActionsItemHandoverFestoOne : public DispatcherClient {
public:
	ActionsItemHandoverFestoOne();
    virtual ~ActionsItemHandoverFestoOne();
    virtual void send(Event event, int value = 0);
};

#endif /* SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOONEFSM_ACTIONSITEMHANDOVERFESTOONE_H_ */
