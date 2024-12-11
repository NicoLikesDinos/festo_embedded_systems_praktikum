/*
 * ItemSequenceFesto1.h
 *
 *  Created on: 11.12.2024
 *      Author: ftnk1
 */

#ifndef SRC_ITEMSEQUENCE_ITEMSEQUENCEFESTO1_H_
#define SRC_ITEMSEQUENCE_ITEMSEQUENCEFESTO1_H_

#include "ItemSequenceInterface.h"

class ItemSequenceFesto1 : public ItemSequenceInterface{
public:
	ItemSequenceFesto1();
	virtual ~ItemSequenceFesto1();

	void processEvent(DispatcherClient::Event event) override;
};

#endif /* SRC_ITEMSEQUENCE_ITEMSEQUENCEFESTO1_H_ */
