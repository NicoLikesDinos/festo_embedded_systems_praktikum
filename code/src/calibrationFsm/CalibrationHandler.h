/*
 * CalibrationHandler.h
 *
 *  Created on: 13.12.2024
 *      Author: pfks9
 */

#ifndef SRC_CALIBRATIONFSM_CALIBRATIONHANDLER_H_
#define SRC_CALIBRATIONFSM_CALIBRATIONHANDLER_H_

#include "../DispatcherClient.h"

class CalibrationHandler: public DispatcherClient {
public:
	CalibrationHandler();
	virtual ~CalibrationHandler();
};

#endif /* SRC_CALIBRATIONFSM_CALIBRATIONHANDLER_H_ */
