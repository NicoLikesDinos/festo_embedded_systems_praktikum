/*
 * ActionsItemHandoverFestoTwo.h
 *
 *  Created on: 11.12.2024
 *      Author: Paul
 */

#ifndef SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ACTIONSITEMHANDOVERFESTOTWO_H_
#define SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ACTIONSITEMHANDOVERFESTOTWO_H_

#include "../../Events.h"
#include "../../DispatcherClient.h"

class ItemHandoverFestoTwoFsmHandler;

class ActionsItemHandoverFestoTwo {
public:
	ActionsItemHandoverFestoTwo(ItemHandoverFestoTwoFsmHandler *handler);
    virtual ~ActionsItemHandoverFestoTwo();

    virtual void send(int type, int value = 0);
    virtual void syncBelt();
    virtual void stopSyncBelt();
    virtual void setPotentialDistanceTimer();
    virtual void deletePotentialDistanceTimer();
    virtual void checkPotentialDistance();
    //virtual void timerEvent();


private:
    DispatcherClient *m_fsmHandler;
};

#endif /* SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ACTIONSITEMHANDOVERFESTOTWO_H_ */
