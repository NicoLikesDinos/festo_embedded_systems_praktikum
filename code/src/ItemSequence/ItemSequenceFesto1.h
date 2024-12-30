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

#define NOK -1

class ItemSequenceFesto1 : public ItemSequenceBase{
private:

	std::vector<ItemHyperContext> presentItems;
	uint16_t nextItemID;
	ItemTypesForSortingSeq m_currentExpectedItemFesto1;
	ItemTypesForSortingSeq m_expectedAtEndFesto2;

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

	//methode die eine sorting answer an das item schickt
	void sendSortingAnswer(int sortingAnswer, int value_ItemData);

public:
	ItemSequenceFesto1(DispatcherClient *itemSequenceHandler, MotorContext *motorContext);
	virtual ~ItemSequenceFesto1();

	void processEvent(DispatcherClient::Event event) override;

};

#endif /* SRC_ITEMSEQUENCE_ITEMSEQUENCEFESTO1_H_ */
