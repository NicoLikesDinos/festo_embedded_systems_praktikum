/*
 * ItemSequenceFesto1.cpp
 *
 *  Created on: 11.12.2024
 *      Author: ftnk1
 */

#include "ItemSequenceFesto1.h"
#include "ItemSequenceBase.h"
#include "../context/LightContext.h"

ItemSequenceFesto1::ItemSequenceFesto1(DispatcherClient *itemSequenceHandler, MotorContext *motorContext, int handlerCoid)
	: ItemSequenceBase(itemSequenceHandler, motorContext){
	nextItemID = 0;
	m_currentExpectedItemFesto1 = B0;
	m_expectedAtEndFesto2 = B0;
	this->createNewItem();
	newItemAllowed = true;
	setNewItemAllowed(true);
	m_nextItemAllowedCheckTimer = new Timer();
	m_handlerCoid = handlerCoid;
	beltCountLastNewItem = 0;

	LOG("[ITEM_SEQ] itemseq.festo1 created")
}

ItemSequenceFesto1::~ItemSequenceFesto1() {
	deleteAllItems();
	delete m_nextItemAllowedCheckTimer;
}



void ItemSequenceFesto1::processEvent(DispatcherClient::Event event){
	int eventType = event.type;
	int payload = event.value;
	//LOG("[ITEM_SEQ] itemseqfesto1 received event: " << event.type << " with value: " << event.value)
	//process self transitions that apply in every "state"
	switch(eventType){
		case SLIDE_WARNIG:
			if(payload){
				m_warningPresent = true;
				LOG("[ITEM_SEQ] festo1 received warning")
			} else {
				m_warningPresent = false;
				LOG("[ITEM_SEQ] festo1 received warning_clear")
			}
			break;
		case STD_TIMER_EXPIRED:
			{
			int size = presentItems.size();
//			LOG("[ITEM_SEQ] STD_TIMER_EXPIRED itemsPresent: "<< size)
			if(size == 0){
				LOG("[ITEM_SEQ] STD_TIMER_EXPIRED itemPresent received createNewItem")
				setNewItemAllowed(false);
				this->createNewItem();
			}else if(!newItemAllowed ){
				handleNewItemDistanceCheck();
			} else {
				perror("itemseqfesto1 got impossible timer event");
			}}
			break;
		case EXT_ERRASE_CURRENT_ITEM:
			LOG("[ITEM_SEQ] festo1 deleting item after festo2 discarded it")
		case END_SLIDE_MSG:	//item deleted after reaching slide
		case DELETE_ITEM:
			this->deleteItem(payload);
			this->runItemSequence();
			break;
		case NEW_ITEM: 							// not new_item but actually new_item_leaving_LB1
			{
			setNewItemAllowed(false);
			beltCountLastNewItem = m_MotorContext->getBeltCount();
			int timeInMS = m_MotorContext->beltCountToMSEstimate(g_calibrationValues.minBeltCountF1NextItem);
			setNextItemAllowedCheckTimer(timeInMS);
			LOG("[ITEM_SEQ] NEW_ITEM timeInMS: " << timeInMS)
			}

			break;
		case EXT_UPDATE_END:
			LOG("[ITEM_SEQ] festo1 updating itemseq after festo2 had successful item processing")
			this->deleteItem(payload);
			this->updateItemSequence();
			this->runItemSequence();
			break;
		case E_STOP_CLR:
		case RESET_MACHINE:
			m_nextItemAllowedCheckTimer->stop();
			this->m_currentState = IT_SQ_ST_RUNNING;
			m_currentExpectedItemFesto1 = B0;
			m_expectedAtEndFesto2 = B0;
			m_nextSortingAnswerItemData = SORTING_ANSWER_CONSUMED;
			deleteAllItems();
			beltCountLastNewItem = 0;
			setNewItemAllowed(true);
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
			perror("festo1 was in an unexpected state");
			break;
	}
}

//TODO handle error case?: multiple sorting requests received, but no answers sent due to warning status
void ItemSequenceFesto1::processEventInRunning(int eventType, int value_ItemData){
	switch(eventType){
		case SORTING_REQUEST: {
			LOG("[ITEM_SEQ] received sorting request")
			int sortingAnswer = evalSortingRequest(value_ItemData);
			if(sortingAnswer != NOK){
				sendSortingAnswer(sortingAnswer, value_ItemData);
				this->m_nextSortingAnswerItemData = SORTING_ANSWER_CONSUMED;
			} else {
				this->m_nextSortingAnswerItemData = value_ItemData;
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

void ItemSequenceFesto1::processEventInError(int eventType, int value_ItemData){
	switch(eventType){
		case SORTING_REQUEST:
			LOG("[ITEM_SEQ] received sorting request in error")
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

void ItemSequenceFesto1::processEventInErrorSortingRequest(int eventType, int value_ItemData){
	switch(eventType){
		case ERROR_CLR: {
			int sortingAnswer = evalSortingRequest(m_nextSortingAnswerItemData);
			if(sortingAnswer != NOK){
				sendSortingAnswer(sortingAnswer, m_nextSortingAnswerItemData);
				this->m_nextSortingAnswerItemData = SORTING_ANSWER_CONSUMED;
				this->m_currentState = IT_SQ_ST_RUNNING;
			} else {
				LOG("[ITEM_SEQ] itemseqfesto1 slide NOT empty on ERR CLR")
			}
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
    presentItems.insert(presentItems.begin(), std::move(item));

    nextItemID++;
    if(nextItemID >= g_maxItemId){
    	nextItemID = 0;
    }
    setNewItemAllowed(true);
    LOG("[ITEM_SEQ] festo1 created item with id: " << item.itemId)
}

void ItemSequenceFesto1::deleteItem(int itemPayload) {
	int itemId = ((ItemPayload*)&itemPayload)->itemId;
    int indexToRemove = -1;
    for (size_t i = 0; i < presentItems.size(); ++i) {
        if (presentItems[i].itemId == itemId) {
            indexToRemove = static_cast<int>(i);
            break;
        }
    }
    if (indexToRemove != -1) {
        presentItems.erase(presentItems.begin() + indexToRemove);
        LOG("[ITEM_SEQ] festo1 deleted item with ID:" << itemId)
    } else {
        LOG("[ITEM_SEQ] tried deleting item on festo1 that is not known (ID: " << itemId <<" )");
    }
}

void ItemSequenceFesto1::deleteAllItems() {
	presentItems.clear();
	LOG("[ITEM_SEQ] festo1 deleted all items")
}

void ItemSequenceFesto1::runItemSequence(){
	//evaluieren, welches item das neue expected item ist
	//als ausgangspunkt immer das item welches am ende von festo2 erwartet wird nehmen

	m_currentExpectedItemFesto1 = m_expectedAtEndFesto2;


	//iterate over present items and update the expected item, based on the current item sequence
	for (int i = presentItems.size() - 1; i >= 0; --i) {
		bool matches = false;

		switch(presentItems[i].itemType){
			case ItemPayload::ItemType::ITEM_TYPE_HIGH_W_HOLE_W_METAL: // type B
				if(m_currentExpectedItemFesto1 == B0 || m_currentExpectedItemFesto1 == B2){
					matches = true;
				}
				break;
			case ItemPayload::ItemType::ITEM_TYPE_HIGH_W_HOLE_NO_METAL: //type C
				if(m_currentExpectedItemFesto1 == C1){
					matches = true;
				}
				break;
			default:
				//matches = false
				break;
		}

		if(matches){
			switch(m_currentExpectedItemFesto1){
				case B0:
					m_currentExpectedItemFesto1 = C1;
					break;
				case C1:
					m_currentExpectedItemFesto1 = B2;
					break;
				case B2:
					m_currentExpectedItemFesto1 = B0;
					break;
				default:
					//default B0?
					break;
			}
		}
	}
}

void ItemSequenceFesto1::updateItemSequence(){
	//expected item was moved to end of belt on festo2 successfully
	switch(m_expectedAtEndFesto2){
		case B0:
			m_expectedAtEndFesto2 = C1;
			break;
		case C1:
			m_expectedAtEndFesto2 = B2;
			break;
		case B2:
			m_expectedAtEndFesto2 = B0;
			break;
		default:
			//default B0?
			break;
	}
}

int ItemSequenceFesto1::evalSortingRequest(int itemData){//sort answ val: 0 muss raus - val: 1 darf durch
	int sortingAnswer = 0;	//if set to 0 again its for didactical purpose
	setItemType(itemData);
	ItemPayload::ItemType currentItemItemType = ((ItemPayload*)&itemData)->itemType;
	//festo 1: even binary aussortieren

	if(m_warningPresent){							//slide full
		switch(currentItemItemType){
			case ItemPayload::ItemType::ITEM_TYPE_BINARY_0:
			case ItemPayload::ItemType::ITEM_TYPE_BINARY_2:
			case ItemPayload::ItemType::ITEM_TYPE_BINARY_4:
			case ItemPayload::ItemType::ITEM_TYPE_BINARY_6:{
				sortingAnswer = NOK;
				ErrorPayload errorPayload;
				errorPayload.position = ErrorPayload::Positions::LB4;
				errorPayload.itemID = g_invalidItemId;
				this->m_itemSequenceHandler->sendEvent(ERROR_SORTING, *(int*)&errorPayload);
				this->m_currentState = IT_SQ_ST_ERROR_SORTING_REQUEST;
				break;}

			default:
				sortingAnswer = 1;
				break;
		}
		// Fälle bei rutsche voll
		//binär even ->  muss raus, error sorting, auf slide warning(clr) wird answer geschickt
		//binär odd -> nicht raus
		//non binär muss raus -> nicht raus
		//non binär muss nicht raus -> nicht raus
		//unbekannt -> nicht raus
	} else {										//slide empty
		switch(currentItemItemType){
			case ItemPayload::ItemType::ITEM_TYPE_BINARY_1:
			case ItemPayload::ItemType::ITEM_TYPE_BINARY_3:
			case ItemPayload::ItemType::ITEM_TYPE_BINARY_5:
			case ItemPayload::ItemType::ITEM_TYPE_BINARY_7:
				sortingAnswer = 1;
				break;
			case ItemPayload::ItemType::ITEM_TYPE_HIGH_W_HOLE_W_METAL:
				if(m_currentExpectedItemFesto1 == B0 || m_currentExpectedItemFesto1 == B2){
					sortingAnswer = 1;
				} else {
					sortingAnswer = 0;
				}
				break;
			case ItemPayload::ItemType::ITEM_TYPE_HIGH_W_HOLE_NO_METAL:
				if(m_currentExpectedItemFesto1 == C1){
					sortingAnswer = 1;
				} else {
					sortingAnswer = 0;
				}
				break;
			default:
				LOG("[ITEM_SEQ] calculated sorting answer 0 by default")
				sortingAnswer = 0;
				break;
		}
		//Fälle bei rutsche nicht voll
		//binär muss raus -> raus
		//binär muss auf festo2 raus -> nicht raus
		//non binär muss raus -> raus
		//non binär muss nicht raus -> nicht raus
		//unbekannt -> raus
	}
	LOG("[ITEM_SEQ] festo 1 calculated sorting answer: " << sortingAnswer << " for itemtype: " << currentItemItemType)
	return sortingAnswer;
}

void ItemSequenceFesto1::setItemType(int itemData){
	int specificItemId = ((ItemPayload*)&itemData)->itemId;
	ItemPayload::ItemType specificItemType = ((ItemPayload*)&itemData)->itemType;
	for (size_t i = 0; i < presentItems.size(); ++i) {
		if (presentItems[i].itemId == specificItemId) {
			presentItems[i].itemType = specificItemType;
			LOG("[ITEM_SEQ] set itemtype for itemid: " << specificItemId << " type: " << specificItemType)
		}
	}
}

int ItemSequenceFesto1::getItemCoid(const std::vector<ItemHyperContext>& presentItems, int itemPayloadAsInt) {
    int itemId = ((ItemPayload*)&itemPayloadAsInt)->itemId;
    for (size_t i = 0; i < presentItems.size(); ++i) {
        if (presentItems[i].itemId == itemId) {
            return presentItems[i].itemCoid;
        }
    }
    LOG("[ITEM_SEQ] could not find item with id: " << itemId)
    return NOK;
}

void ItemSequenceFesto1::sendSortingAnswer(int sortingAnswer, int value_ItemData){
	int itemcoid = getItemCoid(presentItems, value_ItemData);
	if(itemcoid == NOK){
		LOG("tried sending SORTING_ANSWER to item that does not exist");
	} else {
		MsgSendPulse(itemcoid, -1, SORTING_ANSWER, sortingAnswer);
		this->m_itemSequenceHandler->sendEvent(SORTER, sortingAnswer);
		LOG("[ITEM_SEQ] festo1 sent sorting answer " << sortingAnswer << " for itemtype: " << ((ItemPayload*)&value_ItemData)->itemType)
		OUTPUT("Evaluating item with ID: " << (int)((ItemPayload*)&value_ItemData)->itemId)
		if(((ItemPayload*)&value_ItemData)->itemType <= 7){
			OUTPUT("Binary item of value :" << ((ItemPayload*)&value_ItemData)->itemType)
		} else if(((ItemPayload*)&value_ItemData)->itemType == ItemPayload::ITEM_TYPE_UNKNOWN){
			OUTPUT("detected an unknown item")
		}
		OUTPUT("Average item height :" << (int)((ItemPayload*)&value_ItemData)->height<<"\n")
	}
	this->runItemSequence();
}

void ItemSequenceFesto1::setNextItemAllowedCheckTimer(int timeMS){
	m_nextItemAllowedCheckTimer->set(m_handlerCoid, timeMS, -1, STD_TIMER_EXPIRED);
}

void ItemSequenceFesto1::handleNewItemDistanceCheck(){
	uint32_t minDist = g_calibrationValues.minBeltCountF1NextItem;
	uint32_t traveledDist = m_MotorContext->getBeltCount() - beltCountLastNewItem;
	if(traveledDist < minDist){									//not traveled far enough yet
//		LOG("[ITEM_SEQ] festo1 not traveled far enough yet to create new item   traveledDistOfItem: " << traveledDist << " minDistForNewItem: " << minDist)
		setNextItemAllowedCheckTimer(m_MotorContext->beltCountToMSEstimate(minDist - traveledDist));
	} else {													//traveled further than minBeltCount -> new item o
		LOG("[ITEM_SEQ] festo1 creating new (ghost) item after last item crossed min distance")
		setNewItemAllowed(true);
		this->createNewItem();
	}
}

void ItemSequenceFesto1::setNewItemAllowed(bool newItemShouldBeAllowed){
	if(newItemShouldBeAllowed){
		LOG("[ITEM_SEQ] new item ALLOWED   next expected item-type: " << m_currentExpectedItemFesto1)
		newItemAllowed = true;
		this->m_itemSequenceHandler->sendEvent(SET_LIGHT, LIGHT_NEW_ITEM);
	} else {
		LOG("[ITEM_SEQ] new item  NOT ALLOWED")
		newItemAllowed = false;
		this->m_itemSequenceHandler->sendEvent(SET_LIGHT, LIGHT_WAIT_NEW_ITEM);
	}
}
