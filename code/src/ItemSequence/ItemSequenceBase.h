/*
 * ItemSequenceBase.h
 *
 *  Created on: 11.12.2024
 *      Author: ftnk1
 */

#ifndef SRC_ITEMSEQUENCE_ITEMSEQUENCEBASE_H_
#define SRC_ITEMSEQUENCE_ITEMSEQUENCEBASE_H_

#include "../DispatcherClient.h"

class ItemSequenceBase {
protected:
	enum ItemSequenceStates {
		RUNNING,
		ERROR,
		ERROR_SORTING_REQUEST
	};
	enum ItemTypesForSortingSeq {
		B0,
		C1,
		B2
	};

	int m_currentState;
	int m_currentExpectedItem;


	//TODO move declarations for actions like create new item here to avoid redundancy

	virtual void processEventInRunning(int type, int value) = 0;
	virtual void processEventInError(int type, int value) = 0;
	virtual void processEventInErrorSortingRequest(int type, int value) = 0;
public:
	ItemSequenceBase(DispatcherClient *itemSequenceHandler);
	virtual ~ItemSequenceBase();

	virtual void processEvent(DispatcherClient::Event event) = 0;

	DispatcherClient *m_itemSequenceHandler;

};

#endif /* SRC_ITEMSEQUENCE_ITEMSEQUENCEBASE_H_ */
