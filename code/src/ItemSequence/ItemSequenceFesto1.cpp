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
			//TODO: sorting answer an channel von item schicken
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

void ItemSequenceFesto1::processEventInError(int eventType, int value){
	switch(eventType){
		case SORTING_REQUEST:
			this->m_currentState = IT_SQ_ST_ERROR_SORTING_REQUEST;
			if(this->m_nextSortingAnswerItemData == SORTING_ANSWER_CONSUMED){
				this->m_nextSortingAnswerItemData = value;
			}//else ignored
			break;
		case ERROR_CLR:
			this->m_currentState = IT_SQ_ST_RUNNING;
			break;
		default:
			break;
	}
}

void ItemSequenceFesto1::processEventInErrorSortingRequest(int eventType, int value){
	switch(eventType){
		case ERROR_CLR: {
			int sortingAnswer = evalSortingRequest(m_nextSortingAnswerItemData);
			//MsgSendPulse(, -1, SORTING_ANSWER, sortingAnswer);
			//this->m_itemSequenceHandler->sendEvent(SORTING_ANSWER, sortingAnswer); //TODO: send sorting answer to item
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
        std::cout << "Item with ID " << itemId << " not found." << std::endl;
    }
}


void ItemSequenceFesto1::deleteAllItems() {
	presentItems.clear();
}

void ItemSequenceFesto1::runItemSequence(){//TODO
	//evaluieren, welches item das neue expected item ist

}

void ItemSequenceFesto1::updateItemSequence(){//TODO
	//item was am ende von anlage 2 erwartet wird updaten
	//minifsm eins weiter drehen

}

int ItemSequenceFesto1::evalSortingRequest(int itemData){//TODO
	//handle case where slide is full, so warning, wait for

	//compare with expected item
	//in case of binary, reject or pass, specific to festo1
	return 0;
}


int ItemSequenceFesto1::getItemCoid(const std::vector<ItemHyperContext>& presentItems, int itemPayloadAsInt) {
    uint16_t itemId = static_cast<uint16_t>(itemPayloadAsInt & 0xFFFF);
    for (size_t i = 0; i < presentItems.size(); ++i) {
        if (presentItems[i].itemId == itemId) {
            return presentItems[i].itemCoid;
        }
    }
    return -1; // Sentinel value for "not found"
}
