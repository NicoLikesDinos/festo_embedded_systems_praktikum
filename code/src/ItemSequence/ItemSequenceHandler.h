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
#include "../Events.h"
#include <iostream>
#include <thread>


class ItemSequenceHandler: public DispatcherClient {
private:
	std::thread m_itemSequenceHandlerThread;
	ItemSequenceInterface *m_itemSequence;
	void itemSequenceRoutine();
public:
	ItemSequenceHandler(int festoNumber);
	virtual ~ItemSequenceHandler();
};

#endif /* SRC_ITEMSEQUENCE_ITEMSEQUENCEHANDLER_H_ */
