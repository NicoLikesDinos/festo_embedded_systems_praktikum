/*
 *  ItemFsmHandler.h
 *
 *  Created on: 11.12.2024
 *      Author: LH
 */

#include "ItemFsmHandler.h"

ItemFsmHandler::ItemFsmHandler(MotorContext *motorContext, uint16_t itemID) {
    m_itemThread = std::thread(&ItemFsmHandler::itemRoutine, this, motorContext, itemID);
}

ItemFsmHandler::~ItemFsmHandler() {
    kill();
    m_itemThread.join();
}

void ItemFsmHandler::itemRoutine(MotorContext *motorContext, uint16_t itemID) {

    ActionsItem *actions = new ActionsItem(this, motorContext);
    ContextItem fsmItem(actions, motorContext, itemID);
    while (true) {
        ContextClient::Event event = listen();
        if (event.type == KILL_THREAD) {
            return;
        }
        (fsmItem.*(m_eventsMap[event.type]))(event.value);
    }
}

int ItemFsmHandler::getCoid(){
	return this->m_coid;
}
