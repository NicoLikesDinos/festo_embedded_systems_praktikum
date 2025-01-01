/*
 * ItemSequenceBase.h
 *
 *  Created on: 11.12.2024
 *      Author: ftnk1
 */

#ifndef SRC_ITEMSEQUENCE_ITEMSEQUENCEBASE_H_
#define SRC_ITEMSEQUENCE_ITEMSEQUENCEBASE_H_

#include "../DispatcherClient.h"
#include "../Events.h"
#include "../context/MotorContext.h"
#include "../itemFsm/ItemFsmHandler.h"
#include <vector>
#include <iostream>

#define SORTING_ANSWER_CONSUMED -1
#define NOK -1

class ItemSequenceBase {
protected:
	enum ItemSequenceStates {
		IT_SQ_ST_RUNNING,
		IT_SQ_ST_ERROR,
		IT_SQ_ST_ERROR_SORTING_REQUEST
	};
	enum ItemTypesForSortingSeq {
		B0,
		C1,
		B2
	};
	struct ItemHyperContext {
	    std::unique_ptr<ItemFsmHandler> itemFsmHandler = nullptr; //smart pointer
	    ItemPayload::ItemType itemType = {};
	    int itemId = {};
	    int itemCoid = {};
	};

	int m_currentState;
	int m_nextSortingAnswerItemData;
	MotorContext *m_MotorContext;
	bool m_warningPresent;
	bool m_waitingToDeliverSortingAnswer;

	//TODO move declarations for actions like create new item here to avoid redundancy

	//TODO move implementations of these to base.cpp because of redundancy
	virtual void processEventInRunning(int type, int value) = 0;
	virtual void processEventInError(int type, int value) = 0;
	virtual void processEventInErrorSortingRequest(int type, int value) = 0;

public:
	ItemSequenceBase(DispatcherClient *itemSequenceHandler, MotorContext *motorContext);
	virtual ~ItemSequenceBase();
	virtual void processEvent(DispatcherClient::Event event) = 0;
	DispatcherClient *m_itemSequenceHandler;
};

#endif /* SRC_ITEMSEQUENCE_ITEMSEQUENCEBASE_H_ */
