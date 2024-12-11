/*
 * ItemSequenceFesto2.h
 *
 *  Created on: 11.12.2024
 *      Author: ftnk1
 */

#ifndef SRC_ITEMSEQUENCE_ITEMSEQUENCEFESTO2_H_
#define SRC_ITEMSEQUENCE_ITEMSEQUENCEFESTO2_H_

#include "ItemSequenceInterface.h"

class ItemSequenceFesto2 : public ItemSequenceInterface{
public:
	ItemSequenceFesto2();
	virtual ~ItemSequenceFesto2();

	void processEvent(DispatcherClient::Event event) override;
};

#endif /* SRC_ITEMSEQUENCE_ITEMSEQUENCEFESTO2_H_ */
