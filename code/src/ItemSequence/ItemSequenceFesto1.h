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
private:
	std::vector<int> itemsOnFesto1;
	std::vector<int> itemsOnFesto2;

	void processEventInRunning(int type, int value) override;
	void processEventInError(int type, int value) override;
	void processEventInErrorSortingRequest(int type, int value) override;

	void runItemSequence();
	void updateItemSequence();
	void deleteItem(int itemId);
	void createNewItem();

public:
	ItemSequenceFesto1(DispatcherClient *itemSequenceHandler);
	virtual ~ItemSequenceFesto1();

	void processEvent(DispatcherClient::Event event) override;
};

#endif /* SRC_ITEMSEQUENCE_ITEMSEQUENCEFESTO1_H_ */
