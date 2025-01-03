/*
 *  itemFsmHandler.h
 *
 *  Created on: 11.12.2024
 *      Author: LH
 */

#ifndef SRC_ITEMFSM_ITEMFSMHANDLER_H_
#define SRC_ITEMFSM_ITEMFSMHANDLER_H_

#include "../ContextClient.h"
#include "ContextItem.h"
#include "ActionsItem.h"
#include "../Events.h"
#include <thread>
#include <map>

class ItemFsmHandler: public ContextClient {
private:
    typedef void (ContextItem::* fmptr)(uint32_t val);

    std::thread m_itemThread;

  std::map<int, fmptr> m_eventsMap = {
    {LB1, &ContextItem::lightBarrier1},
    {HS_SAMPLE, &ContextItem::heightSensorSample},
    {LB2, &ContextItem::lightBarrier2},
    {METAL, &ContextItem::metal},
    {SORTING_ANSWER, &ContextItem::sortingAnswer},
    {LB3, &ContextItem::lightBarrier3},
    {LB4, &ContextItem::lightBarrier4},
	{MESSAGE_INIT_ITEM, &ContextItem::initItemMsg},
    {IN_SENSOR_TIMER, &ContextItem::inSensorTimer},
    {STD_TIMER_EXPIRED, &ContextItem::timerEvent},
    };

    void itemRoutine(MotorContext *motorContext, uint16_t itemID);
public:
    ItemFsmHandler(MotorContext *motorContext, uint16_t itemID);
    virtual ~ItemFsmHandler();
    int getCoid();
};

#endif /* SRC_ITEMFSM_ITEMFSMHANDLER_H_ */
