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
#include "../context/MotorContext.h"
#include "../Timer.h"
#include "../global.h"
#include "../util.h"
#include "../EvalItemType.h"
#include "ContextItemData.h"
#include "../Events.h"


class ActionsItem {
public:
    
    ContextClient *m_handler;
    MotorContext *m_motorContext;
	Timer *m_potentialDistanceTimer;
	Timer *m_inSensorTimer;

    ActionsItem(ContextClient *handler, MotorContext *motorContext);
    virtual ~ActionsItem();

    virtual void send(int event, int value = 0);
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
    virtual bool validateDistance(ContextItemData *data, uint32_t minDistAtNextSensor);
    virtual void initItem(ContextItemData *data);
    virtual void moveFast(uint16_t itemID);
    virtual void moveSlow(uint16_t itemID);
    virtual void unregisterAtMotor(uint16_t itemID);
    virtual void setPotentialDistanceTimer(ContextItemData *data, uint32_t minDistAtNextSensor);
    virtual void deletePotentialDistanceTimer();
    virtual bool checkPotentialDistance(ContextItemData *data, uint32_t maxDistAtNextSensor);
    virtual void enterMetalValue(ContextItemData *data);
    virtual void unregisterFromAll(uint16_t itemID);
    virtual void addSample(ContextItemData *data, uint32_t);
    virtual void evalType(ContextItemData *data);
    virtual void validatedType(ContextItemData *data);
    virtual void setBeltCountInSensor(ContextItemData *data);
    virtual void setInSensorTimer(ContextItemData *data);
    virtual void deleteInSensorTimer();
    virtual bool checkInSensorDistance(ContextItemData *data);
    virtual bool checkTooHigh(DispatcherClient::Event event, ContextItemData *data);
    //virtual void printHeightValues(ContextItemData *data);


};    

#endif
