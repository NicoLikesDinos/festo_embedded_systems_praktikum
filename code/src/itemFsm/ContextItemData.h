/*
 * ContextMachineData.h
 *
 *  Created on: 04.12.2024
 *      Author: pfks9
 */

#ifndef SRC_MACHINEFSM_CONTEXTMACHINEDATA_H_
#define SRC_MACHINEFSM_CONTEXTMACHINEDATA_H_

#include "../Events.h"

class ContextMachineData {
public:
	ContextMachineData();
	virtual ~ContextMachineData();
	ErrorPayload errorPayload;

};

#endif /* SRC_MACHINEFSM_CONTEXTMACHINEDATA_H_ */
