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
public:
	ContextItemHandoverDataFestoTwo();
	virtual ~ContextItemHandoverDataFestoTwo();
	ErrorPayload errorPayload;
	BeltSpeed presentFestoOneBeltSpeed = STOP;

};

#endif /* SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_CONTEXTITEMHANDOVERDATAFESTOTWO_H_ */
