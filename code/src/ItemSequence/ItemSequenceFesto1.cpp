/*
 * ItemSequenceFesto1.cpp
 *
 *  Created on: 11.12.2024
 *      Author: ftnk1
 */

#include "ItemSequenceFesto1.h"

#include "ItemSequenceBase.h"

ItemSequenceFesto1::ItemSequenceFesto1(DispatcherClient *itemSequenceHandler, MotorContext *motorContext)
	: ItemSequenceBase(itemSequenceHandler, motorContext){
	nextItemID = 0;
	m_currentExpectedItemFesto1 = B0;
	m_expectedAtEndFesto2 = B0;
	this->createNewItem();
}

ItemSequenceFesto1::~ItemSequenceFesto1() {
	deleteAllItems();
}

void ItemSequenceFesto1::processEvent(DispatcherClient::Event event){
	int eventType = event.type;
	int payload = event.value;

	//process self transitions that apply in every "state"
	switch(eventType){
		case SLIDE_WARNIG:
			if(payload){
				m_warningPresent = true;
			} else {
				m_warningPresent = false;
			}
			break;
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
		case E_STOP_CLR:
		case RESET_MACHINE:
			this->m_currentState = IT_SQ_ST_RUNNING;
			m_currentExpectedItemFesto1 = B0;
			m_expectedAtEndFesto2 = B0;
			m_nextSortingAnswerItemData = SORTING_ANSWER_CONSUMED;
			deleteAllItems();
			nextItemID = 0;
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

void ItemSequenceFesto1::processEventInRunning(int eventType, int value_ItemData){
	switch(eventType){
		case SORTING_REQUEST: {
			int sortingAnswer = evalSortingRequest(value_ItemData);
			sendSortingAnswer(sortingAnswer, value_ItemData);
			this->m_itemSequenceHandler->sendEvent(SORTER, sortingAnswer);
			break;
		}
		default:
			if(ERROR_EVENT_START < eventType && eventType < ERROR_EVENT_END){
				this->m_currentState = IT_SQ_ST_ERROR;
			}
			break;
	}
}

void ItemSequenceFesto1::processEventInError(int eventType, int value_ItemData){
	switch(eventType){
		case SORTING_REQUEST:
			this->m_currentState = IT_SQ_ST_ERROR_SORTING_REQUEST;
			if(this->m_nextSortingAnswerItemData == SORTING_ANSWER_CONSUMED){
				this->m_nextSortingAnswerItemData = value_ItemData;
			}//else ignored
			break;
		case ERROR_CLR:
			this->m_currentState = IT_SQ_ST_RUNNING;
			break;
		default:
			break;
	}
}

void ItemSequenceFesto1::processEventInErrorSortingRequest(int eventType, int value_ItemData){
	switch(eventType){
		case ERROR_CLR: {
			int sortingAnswer = evalSortingRequest(m_nextSortingAnswerItemData);
			sendSortingAnswer(sortingAnswer, value_ItemData);
			this->m_itemSequenceHandler->sendEvent(SORTER, sortingAnswer);
			this->m_nextSortingAnswerItemData = SORTING_ANSWER_CONSUMED;
			break;
		}
		default:
			break;
	}
}

void ItemSequenceFesto1::createNewItem() {
    ItemHyperContext item;
    item.itemFsmHandler.reset(new ItemFsmHandler(this->m_MotorContext, nextItemID)); // smart pointer
    item.itemCoid = item.itemFsmHandler->getCoid();
    item.itemId = nextItemID;
    item.itemType = ItemPayload::ItemType::ITEM_TYPE_UNKNOWN;
    presentItems.push_back(std::move(item));
}


void ItemSequenceFesto1::deleteItem(int itemId) {
    int indexToRemove = -1;
    for (size_t i = 0; i < presentItems.size(); ++i) {
        if (presentItems[i].itemId == itemId) {
            indexToRemove = static_cast<int>(i);
            break;
        }
    }

    if (indexToRemove != -1) {
        presentItems.erase(presentItems.begin() + indexToRemove);
    } else {
        perror("tried deleting item that is not known on festo1");
    }
}


void ItemSequenceFesto1::deleteAllItems() {
	presentItems.clear();
}

void ItemSequenceFesto1::runItemSequence(){//TODO
	//evaluieren, welches item das neue expected item ist
	//als ausgangspunkt immer das item welches am ende von festo2 erwartet wird nehmen.

}

void ItemSequenceFesto1::updateItemSequence(){//TODO
	//item wurde von festo2 planmäßig weggenommen
	//item was am ende von anlage 2 erwartet wird updaten
	//minifsm eins weiter drehen

}

int ItemSequenceFesto1::evalSortingRequest(int itemData){//TODO
	int sortingAnswer = 0;
	//handle case where slide is full, so warning, wait for slide empty and then answer


	if(m_warningPresent){
		// Fälle bei rutsche voll
		//binär muss raus -> error sorting, (at lb4) auf error clr warten, dann sorting answer etc senden
		//binär muss auf festo2 raus -> nicht raus
		//non binär muss raus -> nicht raus
		//non binär muss nicht raus -> nicht raus
		//unbekannt -> nicht raus
	} else {
		//Fälle bei rutsche nicht voll
		//binär muss raus -> raus
		//binär muss auf festo2 raus -> nicht raus
		//non binär muss raus -> raus
		//non binär muss nicht raus -> nicht raus
		//unbekannt -> raus
	}





	//compare item sending request with expected item

	return sortingAnswer;
}


int ItemSequenceFesto1::getItemCoid(const std::vector<ItemHyperContext>& presentItems, int itemPayloadAsInt) {
    uint16_t itemId = ((ItemPayload*)&itemPayloadAsInt)->itemId;
    for (size_t i = 0; i < presentItems.size(); ++i) {
        if (presentItems[i].itemId == itemId) {
            return presentItems[i].itemCoid;
        }
    }
    return NOK;
}

void ItemSequenceFesto1::sendSortingAnswer(int sortingAnswer, int value_ItemData){
	int itemcoid = getItemCoid(presentItems, value_ItemData);
	if(itemcoid == NOK){
		perror("tried sending SORTING_ANSWER to item that does not exist");
	} else {
		MsgSendPulse(itemcoid, -1, SORTING_ANSWER, sortingAnswer);
		this->m_itemSequenceHandler->sendEvent(SORTING_ANSWER, sortingAnswer);
	}

}


