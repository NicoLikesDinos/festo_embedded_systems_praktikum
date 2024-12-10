/*
 * 	ItemHandoverFestoOneFsmHandler.cpp
 *
 *  Created on: 10.12.2024
 *  Author: Paul
 */

#include "ItemHandoverFestoOneFsmHandler.h"

ItemHandoverFestoOneFsmHandler::ItemHandoverFestoOneFsmHandler() {
	m_fsmHandlingThread = std::thread(&ItemHandoverFestoOneFsmHandler::fsmRoutine, this);
}

ItemHandoverFestoOneFsmHandler::~ItemHandoverFestoOneFsmHandler() {
	kill();
	m_fsmHandlingThread.join();
}

void ItemHandoverFestoOneFsmHandler::fsmRoutine(){
	for(auto pair : m_eventsMap){
		DispatcherClient::subscribe(pair.first);
	}


	ActionsItemHandoverFestoOne *actions = new ActionsItemHandoverFestoOne(this);
	ContextItemHandoverFestoOne fsmItemHandoverFestoOne(actions);
	while(true){
		DispatcherClient::Event event = listen();

		if(event.type == KILL_THREAD){
			return;
		}

		//call events of map according to event types
		(fsmItemHandoverFestoOne.*(m_eventsMap[event.type]))(event.value);
	}
}



