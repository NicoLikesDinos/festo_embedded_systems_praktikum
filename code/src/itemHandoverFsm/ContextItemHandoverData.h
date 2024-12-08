/*
 *  ContextItemHandoverData.h
 *
 *  Created on: 08.12.2024
 *      Author: Paul
 */

#ifndef SRC_ITEMHANDOVERFSM_CONTEXTITEMHANDOVER_H_
#define SRC_ITEMHANDOVERFSM_CONTEXTITEMHANDOVER_H_

#include "../Events.h"

class ContextItemHandoverData {
public:
	ContextItemHandoverData();
	virtual ~ContextItemHandoverData();
	ErrorPayload errorPayload;

};

#endif /* SRC_ITEMHANDOVERFSM_CONTEXTITEMHANDOVER_H_ */
