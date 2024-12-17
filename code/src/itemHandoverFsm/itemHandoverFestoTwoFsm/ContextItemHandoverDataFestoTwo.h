/*
 *  ContextItemHandoverDataFestoTwo.h
 *
 *  Created on: 08.12.2024
 *      Author: Paul
 */

#ifndef SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_CONTEXTITEMHANDOVERDATAFESTOTWO_H_
#define SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_CONTEXTITEMHANDOVERDATAFESTOTWO_H_

#include "../../Events.h"

class ContextItemHandoverDataFestoTwo {
private:

public:
	ContextItemHandoverDataFestoTwo();
	virtual ~ContextItemHandoverDataFestoTwo();

	ErrorPayload errorPayload;
	BeltSpeedMessage::BeltSpeed presentFestoOneBeltSpeed = BeltSpeedMessage::STOP;
	ItemPayload itemPayload = {0, ItemPayload::ITEM_TYPE_UNKNOWN, 0};
	// TODO Save data of item from Festo 1 received with EXT_ITEM_DATA during transition from IDLE to WaitingForItem
};

#endif /* SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_CONTEXTITEMHANDOVERDATAFESTOTWO_H_ */
