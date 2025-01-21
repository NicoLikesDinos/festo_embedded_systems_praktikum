/*
 * ItemSequenceFesto2.cpp
 *
 *  Created on: 11.12.2024
 *      Author: ftnk1
 */

#include "ItemSequenceFesto2.h"
#define KILL_ITEM 2



ItemSequenceFesto2::ItemSequenceFesto2(DispatcherClient *itemSequenceHandler, MotorContext *motorContext)
	: ItemSequenceBase(itemSequenceHandler, motorContext){
	m_itemHeight = 0;
	m_currentExpectedItemFesto2 = B0;
	createNewItem();
	LOG("[ITEM_SEQ] itemseq.festo2 created")
}

ItemSequenceFesto2::~ItemSequenceFesto2() {
	delete m_currentItemFesto2;
}

void ItemSequenceFesto2::processEvent(DispatcherClient::Event event){
	int eventType = event.type;
	int payload = event.value;
	//LOG("[ITEM_SEQ] itemseqfesto2 received event: " << event.type << " with value: " << event.value)
	//process self transitions
	switch(eventType){
		case SLIDE_WARNIG:
			if(payload){
				m_warningPresent = true;
				LOG("[ITEM_SEQ] festo2 received warning")
			} else {
				m_warningPresent = false;
				LOG("[ITEM_SEQ] festo2 received warning_clear")
			}
			break;
		case MESSAGE_INIT_ITEM:
			initCurrentItem(payload);
			break;
		case END_BELT_MSG:
			this->m_itemSequenceHandler->sendEvent(EXT_UPDATE_END, payload);
			updateItemSequence();
			break;
		case DELETE_ITEM:
		case LEAVING_MSG:
			if(m_currentItemFesto2->itemId != NOK){//in case item is already deleted, avoid sending msg to festo2
				uint16_t itemToDelte_id = ((ItemPayload*)&payload)->itemId;
				if(m_currentItemFesto2->itemId == itemToDelte_id){
					LOG("[ITEM_SEQ] festo2 deleted item with id: " << m_currentItemFesto2->itemId)

					delete m_currentItemFesto2;
					createNewItem();
					this->m_itemSequenceHandler->sendEvent(EXT_ERRASE_CURRENT_ITEM, payload);
				}
			}
			break;
		case E_STOP_CLR:
		case RESET_MACHINE:

			LOG("[ITEM_SEQ] festo2 reset and deleted item with id: " << m_currentItemFesto2->itemId)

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
			LOG("[ITEM_SEQ] festo 2 received sorting request")
			m_currentItemFesto2->itemType = ((ItemPayload*)&value_ItemData)->itemType;
			m_itemHeight = ((ItemPayload*)&value_ItemData)->height;
			int sortingAnswer = evalSortingRequest(value_ItemData);
			if(sortingAnswer != NOK){
				sendSortingAnswer(sortingAnswer);
				this->m_nextSortingAnswerItemData = SORTING_ANSWER_CONSUMED;
			}
			break;
		}
		default:
			if(ERROR_EVENT_START < eventType && eventType < ERROR_EVENT_END){
				if(eventType != ERROR_CLR){
					this->m_currentState = IT_SQ_ST_ERROR;
				} // else ignore
			}
			break;
	}
}

void ItemSequenceFesto2::processEventInError(int eventType, int value_ItemData){
	switch(eventType){
		case SORTING_REQUEST:
			LOG("[ITEM_SEQ] received sorting request in error")
			m_currentItemFesto2->itemType = ((ItemPayload*)&value_ItemData)->itemType;
			m_itemHeight = ((ItemPayload*)&value_ItemData)->height;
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
			if(sortingAnswer != NOK){
				sendSortingAnswer(sortingAnswer);
				this->m_nextSortingAnswerItemData = SORTING_ANSWER_CONSUMED;
				if(sortingAnswer != KILL_ITEM){
					this->m_currentState = IT_SQ_ST_RUNNING;
				}
			} else {
				LOG("[ITEM_SEQ] itemseqfesto2 slide NOT empty on ERR CLR")
			}
			break;
		}
		default:
			break;
	}
}

int ItemSequenceFesto2::evalSortingRequest(int itemData){
	int sortingAnswer = 0;
	ItemPayload::ItemType currentItemItemType = ((ItemPayload*)&itemData)->itemType;
	//festo 2: odd binary aussortieren

	//binär even: egal was, -> error, muss entfernt werden, error at LB2, delete item
	//in this case, the sorting answer is of no use, because the item is already deleted
	switch(currentItemItemType){
		case ItemPayload::ItemType::ITEM_TYPE_BINARY_0:
		case ItemPayload::ItemType::ITEM_TYPE_BINARY_2:
		case ItemPayload::ItemType::ITEM_TYPE_BINARY_4:
		case ItemPayload::ItemType::ITEM_TYPE_BINARY_6:
		case ItemPayload::ItemType::ITEM_TYPE_MISMATCH_BINARY:
		case ItemPayload::ItemType::ITEM_TYPE_MISMATCH_BINARY_EVEN: {
			sortingAnswer = KILL_ITEM;
			ErrorPayload errorPayload;
			errorPayload.position = ErrorPayload::Positions::LB2;
			errorPayload.itemID = g_invalidItemId;
			this->m_itemSequenceHandler->sendEvent(ERROR_SORTING, *(int*)&errorPayload);

			LOG("[ITEM_SEQ] festo 2 calculated sorting answer: " << sortingAnswer << "for itemtype: " << currentItemItemType << " which is a wrong binary")
			return sortingAnswer;
		}
		default:
			break;
	}

	if(m_warningPresent){		//slide full
		switch(currentItemItemType){
			case ItemPayload::ItemType::ITEM_TYPE_HIGH_W_HOLE_W_METAL:
				if(m_currentExpectedItemFesto2 == B0 || m_currentExpectedItemFesto2 == B2){
					sortingAnswer = 1;
				} else {
					sortingAnswer = getNokSortingAnswerAndSendErrorSortingLB4();
				}
				break;
			case ItemPayload::ItemType::ITEM_TYPE_HIGH_W_HOLE_NO_METAL:
				if(m_currentExpectedItemFesto2 == C1){
					sortingAnswer = 1;
				} else {
					sortingAnswer = getNokSortingAnswerAndSendErrorSortingLB4();
				}
				break;
			case ItemPayload::ItemType::ITEM_TYPE_BINARY_1:
			case ItemPayload::ItemType::ITEM_TYPE_BINARY_3:
			case ItemPayload::ItemType::ITEM_TYPE_BINARY_5:
			case ItemPayload::ItemType::ITEM_TYPE_BINARY_7:
			case ItemPayload::ItemType::ITEM_TYPE_MISMATCH_BINARY_ODD:
			default:
				sortingAnswer = getNokSortingAnswerAndSendErrorSortingLB4();

				break;
		}
		//non binär in sequenz: durch
		//binär odd: raus, error sorting, auf slide warning(clr) warten und dann aussortieren
		//non binär (bzw egal was) nicht in sequenz: raus, error sorting, auf slide warning(clr) warten....

	} else { 				//slide empty

		switch(currentItemItemType){
			case ItemPayload::ItemType::ITEM_TYPE_HIGH_W_HOLE_W_METAL:
				if(m_currentExpectedItemFesto2 == B0 || m_currentExpectedItemFesto2 == B2){
					sortingAnswer = 1;
				} else {
					sortingAnswer = 0;
				}
				break;
			case ItemPayload::ItemType::ITEM_TYPE_HIGH_W_HOLE_NO_METAL:
				if(m_currentExpectedItemFesto2 == C1){
					sortingAnswer = 1;
				} else {
					sortingAnswer = 0;
				}
				break;
			case ItemPayload::ItemType::ITEM_TYPE_BINARY_1:
			case ItemPayload::ItemType::ITEM_TYPE_BINARY_3:
			case ItemPayload::ItemType::ITEM_TYPE_BINARY_5:
			case ItemPayload::ItemType::ITEM_TYPE_BINARY_7:
				sortingAnswer = 0;
				break;

			default:
				LOG("[ITEM_SEQ] calculated sorting answer 0 by default")
				sortingAnswer = 0;
				break;
		}

		//non binär in sequenz: druch
		//binär odd: raus
		//non binär nicht in sequenz: raus

	}
	LOG("[ITEM_SEQ] festo 2 calculated sorting answer: " << sortingAnswer << " for itemtype: " << currentItemItemType)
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
    ItemHyperContext *item = new ItemHyperContext();		//TODO change to smart pointer
    item->itemFsmHandler.reset(new ItemFsmHandler(this->m_MotorContext, NOK)); // smart pointer
    item->itemCoid = NOK;
    item->itemId = NOK;
    item->itemType = ItemPayload::ItemType::ITEM_TYPE_UNKNOWN;
    m_currentItemFesto2 = item;

    LOG("[ITEM_SEQ] festo2 created item with id: " << NOK)
}

void ItemSequenceFesto2::initCurrentItem(int itemPayload){  //not checking for double init
	if(m_currentItemFesto2 != nullptr){

		m_currentItemFesto2->itemCoid = m_currentItemFesto2->itemFsmHandler->getCoid();
		m_currentItemFesto2->itemId = ((ItemPayload*)&itemPayload)->itemId;
		m_currentItemFesto2->itemType = ((ItemPayload*)&itemPayload)->itemType;
		MsgSendPulse(m_currentItemFesto2->itemCoid, -1, MESSAGE_INIT_ITEM, itemPayload);

		LOG("[ITEM_SEQ] festo 2 initialized item with id: " << m_currentItemFesto2->itemId << " and type: " << m_currentItemFesto2->itemType)
	} else {
		LOG("tried initializing item on festo2 that was nullptr");
	}
}

void ItemSequenceFesto2::sendSortingAnswer(int sortingAnswer){
	if(m_currentItemFesto2 != nullptr){
		int coid = m_currentItemFesto2->itemCoid;
		if(coid != NOK){
			MsgSendPulse(coid, -1, SORTING_ANSWER, sortingAnswer);
			if(sortingAnswer != KILL_ITEM){
				this->m_itemSequenceHandler->sendEvent(SORTER, sortingAnswer);
			}
			LOG("[ITEM_SEQ] festo2 sent sorting answer " << sortingAnswer << " for itemtype: " << m_currentItemFesto2->itemType)
			OUTPUT("Evaluating item with ID: " << (int)m_currentItemFesto2->itemId)
			if(m_currentItemFesto2->itemType <= 7){
				OUTPUT("Binary item of value :" << m_currentItemFesto2->itemType)
			} else if((m_currentItemFesto2->itemType >= ItemPayload::ITEM_TYPE_MISMATCH_BINARY) && (m_currentItemFesto2->itemType < ItemPayload::ITEM_TYPE_UNKNOWN)){
				OUTPUT("Binary item mismatch")
			} else if(m_currentItemFesto2->itemType == ItemPayload::ITEM_TYPE_UNKNOWN){
				OUTPUT("detected an unknown item")
			} else if(m_currentItemFesto2->itemType == ItemPayload::ITEM_TYPE_MISMATCH){
				OUTPUT("detected an item mismatch")
			}
			OUTPUT("Average item height :" << (int) m_itemHeight << "\n")
		} else {
			LOG("tried sending sorting answer to uninitialized item");
		}
	} else {
		LOG("tried sending sorting answer to item on festo2 that was nullptr");
	}
}

int ItemSequenceFesto2::getNokSortingAnswerAndSendErrorSortingLB4(){
	LOG("[ITEM_SEQ] itemseqfesto2 ERROR SORTING")
	ErrorPayload errorPayload;
	errorPayload.position = ErrorPayload::Positions::LB4;
	errorPayload.itemID = g_invalidItemId;
	this->m_itemSequenceHandler->sendEvent(ERROR_SORTING, *(int*)&errorPayload);
	this->m_currentState = IT_SQ_ST_ERROR_SORTING_REQUEST;
	return NOK;
}
