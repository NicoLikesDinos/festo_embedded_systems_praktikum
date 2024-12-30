/*
 * ItemSequenceFesto2.cpp
 *
 *  Created on: 11.12.2024
 *      Author: ftnk1
 */

#include "ItemSequenceFesto2.h"

ItemSequenceFesto2::ItemSequenceFesto2(DispatcherClient *itemSequenceHandler, MotorContext *motorContext)
	: ItemSequenceBase(itemSequenceHandler, motorContext){
	m_currentExpectedItemFesto2 = B0;
	createNewItem();
}

ItemSequenceFesto2::~ItemSequenceFesto2() {
	delete m_currentItemFesto2;
}

void ItemSequenceFesto2::processEvent(DispatcherClient::Event event){//TODO
	int eventType = event.type;
	int payload = event.value;

	//process self transitions
	switch(eventType){
		case SLIDE_WARNIG:
			if(payload){
				m_warningPresent = true;
			} else {
				m_warningPresent = false;

				//calculate sorting answer and reply to pending sorting request
				if(m_waitingToDeliverSortingAnswer){
					int sortingAnswer = evalSortingRequest(m_nextSortingAnswerItemData);
					sendSortingAnswer(sortingAnswer, m_nextSortingAnswerItemData);
					m_nextSortingAnswerItemData = SORTING_ANSWER_CONSUMED;
					m_waitingToDeliverSortingAnswer = false;
				}//else ignored
			}
			break;
		case EXT_ITEM_DATA:
			initCurrentItem(payload);
			break;
		case END_BELT_MSG:
			this->m_itemSequenceHandler->sendEvent(EXT_UPDATE_END, payload);
			break;
		case LEAVING_MSG: //an philipp: muss hier nicht auch send(ext_errase_current.. gemacht werden? ist nicht in der modellierung
			delete m_currentItemFesto2;
			createNewItem();
			break;
		case E_STOP_CLR:
		case RESET_MACHINE:
			this->m_currentState = IT_SQ_ST_RUNNING;
			m_currentExpectedItemFesto2 = B0;
			m_nextSortingAnswerItemData = SORTING_ANSWER_CONSUMED;
			delete m_currentItemFesto2;
			createNewItem();
			break;
		//TODO
		//TODO
		//TODO
		default:
			break;
	}
}


void ItemSequenceFesto2::processEventInRunning(int eventType, int value_ItemData){//TODO


}
void ItemSequenceFesto2::processEventInError(int eventType, int value_ItemData){//TODO


}
void ItemSequenceFesto2::processEventInErrorSortingRequest(int eventType, int value_ItemData){//TODO


}

int ItemSequenceFesto2::evalSortingRequest(int itemData){
	int sortingAnswer = 0;


	//TODO


	return sortingAnswer;
}


void ItemSequenceFesto2::createNewItem() {
    ItemHyperContext *item = new ItemHyperContext();
    item->itemFsmHandler.reset(new ItemFsmHandler(this->m_MotorContext, -1)); // smart pointer
    item->itemCoid = -1;
    item->itemId = -1;
    item->itemType = ItemPayload::ItemType::ITEM_TYPE_UNKNOWN;
    m_currentItemFesto2 = item;
}

void ItemSequenceFesto2::initCurrentItem(int itemPayload){
	if(m_currentItemFesto2 != nullptr){

		m_currentItemFesto2->itemCoid = m_currentItemFesto2->itemFsmHandler->getCoid();
		m_currentItemFesto2->itemId = ((ItemPayload*)&itemPayload)->itemId;
		m_currentItemFesto2->itemType = ((ItemPayload*)&itemPayload)->itemType;
		this->m_itemSequenceHandler->sendEvent(MESSAGE_INIT_ITEM, itemPayload);

	} else {
		perror("tried initializing item on festo2 that was nullptr");
	}
}

void ItemSequenceFesto2::sendSortingAnswer(int sortingAnswer, int value_ItemData){
	//TODO

}

//item already exists when recieving
//item init message after recieving info from passitemfsm to item: MESSAGE_INIT_ITEM
//in case of warning when answering sorting request consider everything
//wenn binär falsch error
