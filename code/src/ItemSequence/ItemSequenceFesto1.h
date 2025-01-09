/*
 * ItemSequenceFesto1.h
 *
 *  Created on: 11.12.2024
 *      Author: ftnk1
 */

#ifndef SRC_ITEMSEQUENCE_ITEMSEQUENCEFESTO1_H_
#define SRC_ITEMSEQUENCE_ITEMSEQUENCEFESTO1_H_

#include "ItemSequenceBase.h"
#include <vector>
#include <iostream>



class ItemSequenceFesto1 : public ItemSequenceBase{
public:
	ItemSequenceFesto1(DispatcherClient *itemSequenceHandler, MotorContext *motorContext, int handlerCoid);
	virtual ~ItemSequenceFesto1();
	void processEvent(DispatcherClient::Event event) override;

private:
	std::vector<ItemHyperContext> presentItems;
	uint16_t nextItemID;
	ItemTypesForSortingSeq m_currentExpectedItemFesto1;
	ItemTypesForSortingSeq m_expectedAtEndFesto2;
	Timer *m_nextItemAllowedCheckTimer;
	bool newItemAllowed;
	int m_handlerCoid;
	uint32_t beltCountLastNewItem;

	void processEventInRunning(int type, int value) override;
	void processEventInError(int type, int value) override;
	void processEventInErrorSortingRequest(int type, int value) override;

	void runItemSequence();
	void updateItemSequence();
	void deleteItem(int itemId);
	void createNewItem();
	void deleteAllItems();
	int evalSortingRequest(int itemData);
	void setItemType(int itemData);
	int getItemCoid(const std::vector<ItemHyperContext>& presentItems, int itemIdAsInt);
	void sendSortingAnswer(int sortingAnswer, int value_ItemData);
	void setNextItemAllowedCheckTimer(int timeMS);
	void handleNewItemDistanceCheck();
	void setNewItemAllowed(bool newItemShouldBeAllowed);
};

#endif /* SRC_ITEMSEQUENCE_ITEMSEQUENCEFESTO1_H_ */
