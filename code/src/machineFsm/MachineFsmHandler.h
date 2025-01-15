/*
 * MachineFsmHandler.h
 *
 *  Created on: 10.12.2024
 *      Author: pfks9
 */

#ifndef SRC_MACHINEFSMHANDLER_H_
#define SRC_MACHINEFSMHANDLER_H_

#include "../DispatcherClient.h"
#include "ContextMachine.h"
#include "ActionsMachine.h"
#include "../Events.h"
#include <thread>
#include <map>



class MachineFsmHandler: public DispatcherClient {
private:
	typedef void (ContextMachine::* fmptr)(uint32_t val);

	std::thread m_machineThread;

	std::map<int,fmptr> m_eventsMap = {
			{START_SHORT, &ContextMachine::startShort},
			{START_LONG,  &ContextMachine::startLong},
			{RESET_LONG,  &ContextMachine::resetLong},
			{RESET_SHORT,  &ContextMachine::resetShort},
			{STOP_SHORT,  &ContextMachine::stopShort},
			{CALIBRATION,  &ContextMachine::calibration},
			{EXT_RESET,  &ContextMachine::extReset},
			{ERROR_ITEM_LOST,  &ContextMachine::errorItemLost},
			{ERROR_UNEXPECTED_EVENT,  &ContextMachine::errorUnexpectedEvent},
			{ERROR_SWITCHED_ITEM,  &ContextMachine::errorSwitchedItem},
			{ERROR_SORTING,  &ContextMachine::errorSorting},
			{ERROR_STUCK_ITEM,  &ContextMachine::errorStuckItem},
			{ERROR_TOO_HIGH,  &ContextMachine::errorTooHigh},
			{CONNECTION_LOST,  &ContextMachine::connectionLost},
			{CONNECTION_EST,  &ContextMachine::connectionEst},
			{E_STOP,  &ContextMachine::intEstop},
			{EXT_ESTOP,  &ContextMachine::extEstop},
			{EXT_ESTOP_RESET,  &ContextMachine::extEstopReset},
			{STD_TIMER_EXPIRED, &ContextMachine::timerEvent}
	};


	void machineRoutine(SensorContextReferences sensorContexts, MotorContext* motorContext);
public:
	MachineFsmHandler(SensorContextReferences sensorContexts, MotorContext* motorContext);
	virtual ~MachineFsmHandler();
};

#endif /* SRC_MACHINEFSMHANDLER_H_ */
