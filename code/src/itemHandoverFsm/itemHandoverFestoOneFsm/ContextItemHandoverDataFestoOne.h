/*
 *  ContextItemHandoverDataFestoOne.h
 *
 *  Created on: 08.12.2024
 *      Author: Paul
 */

#ifndef SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOONEFSM_CONTEXTITEMHANDOVERDATAFESTOONE_H_
#define SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOONEFSM_CONTEXTITEMHANDOVERDATAFESTOONE_H_

#include "../../Events.h"

class ContextItemHandoverDataFestoOne {
public:
	ContextItemHandoverDataFestoOne();
	virtual ~ContextItemHandoverDataFestoOne();
	ErrorPayload errorPayload;

};

#endif /* SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOONEFSM_CONTEXTITEMHANDOVERDATAFESTOONE_H_ */
