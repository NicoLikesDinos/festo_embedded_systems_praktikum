/*
 * 	ItemHandoverFestoTwoFsmHandler.cpp
 *
 *  Created on: 10.12.2024
 *  Author: Paul
 */

#include "ItemHandoverFestoTwoFsmHandler.h"

ItemHandoverFestoTwoFsmHandler::ItemHandoverFestoTwoFsmHandler(MotorContext *motorContext) : m_motorContext(motorContext) {
	m_fsmHandlingThread = std::thread(&ItemHandoverFestoTwoFsmHandler::fsmRoutine, this);
}

ItemHandoverFestoTwoFsmHandler::~ItemHandoverFestoTwoFsmHandler() {
	kill();
	m_fsmHandlingThread.join();
}

void ItemHandoverFestoTwoFsmHandler::fsmRoutine(){
	for(auto pair : m_eventsMap){
		DispatcherClient::subscribe(pair.first);
	}

	ActionsItemHandoverFestoTwo *actions = new ActionsItemHandoverFestoTwo(this, m_motorContext);
	ContextItemHandoverFestoTwo fsmItemHandoverFestoTwo(actions);
	while(true){
		DispatcherClient::Event event = listen();

		if(event.type == KILL_THREAD){
			return;
		}
		auto ptr = m_eventsMap[event.type];
		if(ptr == 0){
			LOG("[ItemHandoverFestoTwoHandler] falsches Event: ")
			continue;
		}
		//call events of map according to event types
		(fsmItemHandoverFestoTwo.*(ptr))(event.value);
	}
}



