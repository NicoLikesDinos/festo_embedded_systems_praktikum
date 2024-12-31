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
					sendSortingAnswer(sortingAnswer);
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
			updateItemSequence();
			break;
		case DELETE_ITEM:
		case LEAVING_MSG: //an philipp: muss hier nicht auch send(ext_errase_current.. gemacht werden? ist nicht in der modellierung --- ja doch durchaus, ist ja drin
			if(m_currentItemFesto2->itemId != NOK){
				delete m_currentItemFesto2;
				createNewItem();
				this->m_itemSequenceHandler->sendEvent(EXT_ERRASE_CURRENT_ITEM, payload);
			}
			break;
		case E_STOP_CLR:
		case RESET_MACHINE:
			this->m_currentState = IT_SQ_ST_RUNNING;
			m_currentExpectedItemFesto2 = B0;
			m_nextSortingAnswerItemData = SORTING_ANSWER_CONSUMED;
			delete m_currentItemFesto2;
			createNewItem();
			break;
		default:
			break;
	}

	//process transitions that are dependent on state
	switch(m_currentState){
		case IT_SQ_ST_RUNNING:
			processEventInRunning(eventType, payload);
			break;
		case IT_SQ_ST_ERROR:
			processEventInError(eventType, payload);
			break;
		case IT_SQ_ST_ERROR_SORTING_REQUEST:
			processEventInErrorSortingRequest(eventType, payload);
			break;
		default:
			break;
	}
}


void ItemSequenceFesto2::processEventInRunning(int eventType, int value_ItemData){
	switch(eventType){
		case SORTING_REQUEST: {
			int sortingAnswer = evalSortingRequest(value_ItemData);
			if(!m_warningPresent){
				sendSortingAnswer(sortingAnswer);
				this->m_nextSortingAnswerItemData = SORTING_ANSWER_CONSUMED;
			} else {
				m_nextSortingAnswerItemData = value_ItemData;
			}
			break;
		}
		default:
			if(ERROR_EVENT_START < eventType && eventType < ERROR_EVENT_END){
				this->m_currentState = IT_SQ_ST_ERROR;
			}
			break;
	}
}

void ItemSequenceFesto2::processEventInError(int eventType, int value_ItemData){
	switch(eventType){
		case SORTING_REQUEST:
			this->m_currentState = IT_SQ_ST_ERROR_SORTING_REQUEST;
			if(this->m_nextSortingAnswerItemData == SORTING_ANSWER_CONSUMED){
				this->m_nextSortingAnswerItemData = value_ItemData;
			}//else, additional sorting requests while in error are ignored.
			break;
		case ERROR_CLR:
			this->m_currentState = IT_SQ_ST_RUNNING;
			break;
		default:
			break;
	}
}

void ItemSequenceFesto2::processEventInErrorSortingRequest(int eventType, int value_ItemData){
	switch(eventType){
		case ERROR_CLR: {
			int sortingAnswer = evalSortingRequest(m_nextSortingAnswerItemData);
			if(!m_warningPresent){
				sendSortingAnswer(sortingAnswer);
				this->m_nextSortingAnswerItemData = SORTING_ANSWER_CONSUMED;
			} else {
				m_nextSortingAnswerItemData = value_ItemData;
			}
			this->m_currentState = IT_SQ_ST_RUNNING;
			break;
		}
		default:
			break;
	}
}

int ItemSequenceFesto2::evalSortingRequest(int itemData){
	int sortingAnswer = 0;
	//festo 2: odd binary aussortieren

	//binär even: egal was, -> error, muss entfernt werden, error at LB3, delete item

	if(m_warningPresent){		//slide full

		//binär odd: raus, error sorting, auf slide warning(clr) warten und dann aussortieren
		//non binär in sequenz: durch
		//non binär (bzw egal was) nicht in sequenz: raus, error sorting, auf slide warning(clr) warten....

	} else { 					//slide empty

		//non binär in sequenz: druch
		//binär odd: raus
		//non binär nicht in sequenz: raus

	}


	//TODO


	return sortingAnswer;
}

void ItemSequenceFesto2::updateItemSequence(){
	//method is only called when end belt msg is sent. runitemseq as on festo1 is not necessary

	switch(m_currentExpectedItemFesto2){
		case B0:
			m_currentExpectedItemFesto2 = C1;
			break;
		case C1:
			m_currentExpectedItemFesto2 = B2;
			break;
		case B2:
			m_currentExpectedItemFesto2 = B0;
			break;
		default:
			//default B0?
			break;
	}
}


void ItemSequenceFesto2::createNewItem() {
    ItemHyperContext *item = new ItemHyperContext();
    item->itemFsmHandler.reset(new ItemFsmHandler(this->m_MotorContext, NOK)); // smart pointer
    item->itemCoid = NOK;
    item->itemId = NOK;
    item->itemType = ItemPayload::ItemType::ITEM_TYPE_UNKNOWN;
    m_currentItemFesto2 = item;
}

void ItemSequenceFesto2::initCurrentItem(int itemPayload){  //not checking for double init
	if(m_currentItemFesto2 != nullptr){

		m_currentItemFesto2->itemCoid = m_currentItemFesto2->itemFsmHandler->getCoid();
		m_currentItemFesto2->itemId = ((ItemPayload*)&itemPayload)->itemId;
		m_currentItemFesto2->itemType = ((ItemPayload*)&itemPayload)->itemType;
		MsgSendPulse(m_currentItemFesto2->itemCoid, -1, MESSAGE_INIT_ITEM, itemPayload);

	} else {
		perror("tried initializing item on festo2 that was nullptr");
	}
}

void ItemSequenceFesto2::sendSortingAnswer(int sortingAnswer){
	if(m_currentItemFesto2 != nullptr){
		int coid = m_currentItemFesto2->itemCoid;
		if(coid != NOK){
			MsgSendPulse(coid, -1, SORTING_ANSWER, sortingAnswer);
			this->m_itemSequenceHandler->sendEvent(SORTER, sortingAnswer);

		} else {
			perror("tried sending sorting answer to uninitialized item");
		}
	} else {
		perror("tried sending sorting answer to item on festo2 that was nullptr");
	}
}
