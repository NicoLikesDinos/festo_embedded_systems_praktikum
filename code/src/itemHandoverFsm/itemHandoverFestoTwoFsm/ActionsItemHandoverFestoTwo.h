/*
 * ActionsItemHandoverFestoTwo.h
 *
 *  Created on: 11.12.2024
 *      Author: Paul
 */

#ifndef SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ACTIONSITEMHANDOVERFESTOTWO_H_
#define SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ACTIONSITEMHANDOVERFESTOTWO_H_

#include "../../DispatcherClient.h"
#include "../../Timer.h"
#include <iostream>
#include "../../Events.h"
#include "../../context/MotorContext.h"


class ItemHandoverFestoTwoFsmHandler;

class ActionsItemHandoverFestoTwo {
public:
	ActionsItemHandoverFestoTwo(ItemHandoverFestoTwoFsmHandler *handler, MotorContext *motorContext);
    virtual ~ActionsItemHandoverFestoTwo();

    DispatcherClient *m_fsmHandler;
	Timer *m_timer;
	MotorContext *m_motorContext;
	uint32_t m_startBeltCount;

    virtual void send(int type, int value = 0);
    virtual void syncBelt(BeltSpeedMessage::BeltSpeed presentFestoOneBeltSpeed);
    virtual void stopSyncBelt();
    virtual void setPotentialDistanceTimer();
    virtual void deletePotentialDistanceTimer();
    virtual bool checkPotentialDistance();
    virtual void setStartBeltCount();
};

#endif /* SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ACTIONSITEMHANDOVERFESTOTWO_H_ */
