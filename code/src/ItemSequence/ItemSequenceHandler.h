/*
 * ItemSequenceHandler.h
 *
 *  Created on: 11.12.2024
 *      Author: ftnk1
 */

#ifndef SRC_ITEMSEQUENCE_ITEMSEQUENCEHANDLER_H_
#define SRC_ITEMSEQUENCE_ITEMSEQUENCEHANDLER_H_

#include "../DispatcherClient.h"
#include "../Events.h"
#include <iostream>
#include <thread>
#include "ItemSequenceBase.h"
#include "../context/MotorContext.h"


class ItemSequenceHandler: public DispatcherClient {
private:
	std::thread m_itemSequenceHandlerThread;
	ItemSequenceBase *m_itemSequence;
	void itemSequenceRoutine();
public:
	ItemSequenceHandler(int festoNumber, MotorContext *motorContext);
	virtual ~ItemSequenceHandler();
};

#endif /* SRC_ITEMSEQUENCE_ITEMSEQUENCEHANDLER_H_ */
