/*
 * ItemSequenceHandler.h
 *
 *  Created on: 11.12.2024
 *      Author: ftnk1
 */

#ifndef SRC_ITEMSEQUENCE_ITEMSEQUENCEHANDLER_H_
#define SRC_ITEMSEQUENCE_ITEMSEQUENCEHANDLER_H_

#include "ItemSequenceInterface.h"
#include "../DispatcherClient.h"

class ItemSequenceHandler: public DispatcherClient {
private:
	ItemSequenceInterface m_itemSequence;
public:
	ItemSequenceHandler(int festoNumber);
	virtual ~ItemSequenceHandler();
};

#endif /* SRC_ITEMSEQUENCE_ITEMSEQUENCEHANDLER_H_ */
