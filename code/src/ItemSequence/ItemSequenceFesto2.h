/*
 * ItemSequenceFesto2.h
 *
 *  Created on: 11.12.2024
 *      Author: ftnk1
 */

#ifndef SRC_ITEMSEQUENCE_ITEMSEQUENCEFESTO2_H_
#define SRC_ITEMSEQUENCE_ITEMSEQUENCEFESTO2_H_

#include "ItemSequenceBase.h"

class ItemSequenceFesto2 : public ItemSequenceBase{
public:
	ItemSequenceFesto2(DispatcherClient *itemSequenceHandler, MotorContext *motorContext);
	virtual ~ItemSequenceFesto2();
	void processEvent(DispatcherClient::Event event) override;

private:
	ItemTypesForSortingSeq m_currentExpectedItemFesto2;
	ItemHyperContext *m_currentItemFesto2 = nullptr;

	void processEventInRunning(int type, int value) override;
	void processEventInError(int type, int value) override;
	void processEventInErrorSortingRequest(int type, int value) override;

	void createNewItem();
	void initCurrentItem(int itemPayload);
	int evalSortingRequest(int itemData);
	void sendSortingAnswer(int sortingAnswer, int value_ItemData);
};

#endif /* SRC_ITEMSEQUENCE_ITEMSEQUENCEFESTO2_H_ */
