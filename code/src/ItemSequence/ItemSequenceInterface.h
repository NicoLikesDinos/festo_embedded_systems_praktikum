/*
 * ItemSequenceInterface.h
 *
 *  Created on: 11.12.2024
 *      Author: ftnk1
 */

#ifndef SRC_ITEMSEQUENCE_ITEMSEQUENCEINTERFACE_H_
#define SRC_ITEMSEQUENCE_ITEMSEQUENCEINTERFACE_H_

#include "../DispatcherClient.h"

class ItemSequenceInterface {
public:
	ItemSequenceInterface();
	virtual ~ItemSequenceInterface();

	virtual void processEvent(DispatcherClient::Event event){};
//	virtual void intEStopClr(){};
//	virtual void resetMachine(){};
//	virtual void deleteItem(){};
//	virtual void extErraseCurrentItem(){};
//	virtual void sortingRequest(){};
//	virtual void newItem();
//	virtual void

};

#endif /* SRC_ITEMSEQUENCE_ITEMSEQUENCEINTERFACE_H_ */
