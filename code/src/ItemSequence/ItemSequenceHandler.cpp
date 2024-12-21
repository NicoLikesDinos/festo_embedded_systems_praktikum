/*
 * ItemSequenceHandler.cpp
 *
 *  Created on: 11.12.2024
 *      Author: ftnk1
 */

#include "ItemSequenceHandler.h"
#include "ItemSequenceFesto1.h"
#include "ItemSequenceFesto2.h"
#include "../global.h"
#include "../Events.h"

ItemSequenceHandler::ItemSequenceHandler(int festoNumber, MotorContext *motorContext) {
	if(g_isFesto1){
		m_itemSequence = new ItemSequenceFesto1(this, motorContext);
	} else if(g_isFesto2){
		m_itemSequence = new ItemSequenceFesto2(this, motorContext);
	} //else error
	m_itemSequenceHandlerThread = std::thread(&ItemSequenceHandler::itemSequenceRoutine, this);
}

ItemSequenceHandler::~ItemSequenceHandler() {
	delete m_itemSequence;

	kill();
	m_itemSequenceHandlerThread.join();
}


void ItemSequenceHandler::itemSequenceRoutine(){
	//TODO: subscribe to necessary events, depending on which festo

	while(true){
		DispatcherClient::Event event = listen();
		if(event.type == KILL_THREAD){
			return;
		}

		m_itemSequence->processEvent(event);
	}

}
