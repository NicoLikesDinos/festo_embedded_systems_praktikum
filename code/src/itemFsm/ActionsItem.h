/*
 * ActionsItem.h
 *
 *  Created on: 06.12.2024
 *      Author: LH
 */

#ifndef SRC_ITEMFSM_ACTIONSITEM_H_

#define SRC_ITEMFSM_ACTIONSITEM_H_

#include "../Events.h"
#include "../context/SensorContext.h"
#include "../ContextClient.h"
#include "itemFsmHandler.h"

class ActionsItem {
public:
    
    ContextClient *m_handler;

    virtual ActionsItem();
    virtual ~ActionsItem();

    virtual void send(Event event, int value = 0);
    virtual void deleteItem(Event event);
    virtual void registerAtLB1();	
    virtual void unregisterAtLB1();
    virtual void registerAtLB3();
    virtual void unregisterAtLB3();
    virtual void registerAtLB4();
    virtual void unregisterAtLB4();
    virtual void registerAtMD(); // used to get MSG from MD and LB2
    virtual void unregisterAtMD();
    virtual void registerAtHS();
    virtual void unregisterAtHS();
    virtual void validateDistance();
    virtual void initItem();
    virtual void moveFast();
    virtual void moveSlow();
    virtual void unregisterAtMotor();
    virtual void setPotentialDistanceTimer();
    virtual void deletePotentialDistanceTimer();
    virtual void checkPotentialDistance();
    virtual void enterMetalValue();
    virtual void timerEvent();
    virtual void unregisterFromAll();
    virtual void addSample();

};    



