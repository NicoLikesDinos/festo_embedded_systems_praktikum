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
#include "../util.h"

ItemSequenceHandler::ItemSequenceHandler(MotorContext *motorContext) {
	if(g_isFesto1){
		m_itemSequence = new ItemSequenceFesto1(this, motorContext, this->m_coid);
		LOG("[ITEM_SEQ] itemseqhandler festo1 created")
	} else if(g_isFesto2){
		m_itemSequence = new ItemSequenceFesto2(this, motorContext);
		LOG("[ITEM_SEQ] itemseqhandler festo2 created")
	} //else error
	m_itemSequenceHandlerThread = std::thread(&ItemSequenceHandler::itemSequenceRoutine, this);

}

ItemSequenceHandler::~ItemSequenceHandler() {
	delete m_itemSequence;

	kill();
	m_itemSequenceHandlerThread.join();
}


void ItemSequenceHandler::itemSequenceRoutine(){
	if(g_isFesto1){

		DispatcherClient::subscribe(SLIDE_WARNIG);
		DispatcherClient::subscribe(END_SLIDE_MSG);
		DispatcherClient::subscribe(DELETE_ITEM);
		DispatcherClient::subscribe(EXT_ERRASE_CURRENT_ITEM);
		DispatcherClient::subscribe(NEW_ITEM);
		DispatcherClient::subscribe(EXT_UPDATE_END);
		DispatcherClient::subscribe(E_STOP_CLR);
		DispatcherClient::subscribe(RESET_MACHINE);
		DispatcherClient::subscribe(SORTING_REQUEST);
		DispatcherClient::subscribe(ERROR_CLR);
		DispatcherClient::subscribe(ERROR_VALIDATE_DISTANCE);
		DispatcherClient::subscribe(ERROR_ITEM_LOST);
		DispatcherClient::subscribe(ERROR_UNEXPECTED_EVENT);
		DispatcherClient::subscribe(ERROR_SWITCHED_ITEM);		//wird hierauf wirklich ein error clr gesendet?
		DispatcherClient::subscribe(ERROR_STUCK_ITEM);
		DispatcherClient::subscribe(ERROR_TOO_HIGH);

	} else if(g_isFesto2){

		DispatcherClient::subscribe(SLIDE_WARNIG);
		DispatcherClient::subscribe(MESSAGE_INIT_ITEM);
		DispatcherClient::subscribe(END_BELT_MSG);
		DispatcherClient::subscribe(END_SLIDE_MSG);
		DispatcherClient::subscribe(DELETE_ITEM);
		DispatcherClient::subscribe(LEAVING_MSG);
		DispatcherClient::subscribe(E_STOP_CLR);
		DispatcherClient::subscribe(RESET_MACHINE);
		DispatcherClient::subscribe(SORTING_REQUEST);
		DispatcherClient::subscribe(ERROR_CLR);
		DispatcherClient::subscribe(ERROR_VALIDATE_DISTANCE);
		DispatcherClient::subscribe(ERROR_ITEM_LOST);
		DispatcherClient::subscribe(ERROR_UNEXPECTED_EVENT);
		DispatcherClient::subscribe(ERROR_SWITCHED_ITEM);		//wird hierauf wirklich ein error clr gesendet?
		DispatcherClient::subscribe(ERROR_STUCK_ITEM);
		DispatcherClient::subscribe(ERROR_TOO_HIGH);

	}

	while(true){
		DispatcherClient::Event event = listen();
		if(event.type == KILL_THREAD){
			return;
		}

		m_itemSequence->processEvent(event);
	}

}
