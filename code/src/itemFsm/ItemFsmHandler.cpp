/*
 *  ItemFsmHandler.h
 *
 *  Created on: 11.12.2024
 *      Author: LH
 */

#include "ItemFsmHandler.h"

ItemFsmHandler::ItemFsmHandler() {
    m_itemThread = std::thread(&ItemFsmHandler::itemRoutine, this);
}

ItemFsmHandler::~ItemFsmHandler() {
    kill();
    m_itemThread.join();
}

void ItemFsmHandler::itemRoutine() {

    ActionsItem *actions = new ActionsItem(this);
    ContextItem fsmItem(actions);
    while (true) {
        ContextClient::Event event = listen();
        if (event.type == KILL_THREAD) {
            return;
        }
        (fsmItem.*(m_eventsMap[event.type]))(event.value);
    }
}
