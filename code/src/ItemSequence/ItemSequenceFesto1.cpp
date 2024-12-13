/*
 * ItemSequenceFesto1.cpp
 *
 *  Created on: 11.12.2024
 *      Author: ftnk1
 */

#include "ItemSequenceFesto1.h"
#include "../Events.h"
#include "ItemSequenceBase.h"

ItemSequenceFesto1::ItemSequenceFesto1(DispatcherClient *itemSequenceHandler)
	: ItemSequenceBase(itemSequenceHandler){

	this->createNewItem();
}

ItemSequenceFesto1::~ItemSequenceFesto1() {
	// TODO Auto-generated destructor stub
}

void ItemSequenceFesto1::processEvent(DispatcherClient::Event event){
	int eventType = event.type;
	int payload = event.value;

	//process self transitions that apply in every "state"
	switch(eventType){
		case DELETE_ITEM:
		case EXT_ERRASE_CURRENT_ITEM:
			this->deleteItem(payload);
			this->runItemSequence();
			break;
		case NEW_ITEM:
			this->createNewItem();
			break;
		case EXT_UPDATE_END:
			this->deleteItem(payload);
			this->updateItemSequence();
			this->runItemSequence();
			break;
		default:
			break;
	}

	//process transitions that are dependent on state
	switch(m_currentState){
		case RUNNING:
			processEventInRunning(eventType, payload);
			break;
		case ERROR:
			processEventInError(eventType, payload);
			break;
		case ERROR_SORTING_REQUEST:
			processEventInErrorSortingRequest(eventType, payload);
			break;
		default:
			break;
	}
}

void ItemSequenceFesto1::processEventInRunning(int eventType, int value){
	switch(eventType){//TODO
		case TEST_EXT:
			break;
		default:
			break;
	}
}

void ItemSequenceFesto1::processEventInError(int eventType, int value){
	switch(eventType){//TODO
		case TEST_EXT:
			break;
		default:
			break;
	}
}

void ItemSequenceFesto1::processEventInErrorSortingRequest(int eventType, int value){
	switch(eventType){//TODO
		case TEST_EXT:
			break;
		default:
			break;
	}
}

void ItemSequenceFesto1::createNewItem(){//TODO


}

void ItemSequenceFesto1::deleteItem(int itemId){//TODO


}

void ItemSequenceFesto1::runItemSequence(){//TODO
	//evaluieren, welches item das neue expected item ist

}

void ItemSequenceFesto1::updateItemSequence(){//TODO
	//item was am ende von anlage 2 erwartet wird updaten

}
