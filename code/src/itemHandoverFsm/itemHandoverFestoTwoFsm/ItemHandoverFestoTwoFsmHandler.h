/*
 * ItemHandoverFestoTwoFsmHandler.h
 *
 *  Created on: 10.12.2024
 *      Author: infwfn966
 */

#ifndef SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ITEMHANDOVERFESTOTWOFSMHANDLER_H_
#define SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ITEMHANDOVERFESTOTWOFSMHANDLER_H_

#include <thread>
#include "../../DispatcherClient.h"
#include <map>
#include "ActionsItemHandoverFestoTwo.h"
#include "ContextItemHandoverFestoTwo.h"

class ItemHandoverFestoTwoFsmHandler : public DispatcherClient {
public:
	ItemHandoverFestoTwoFsmHandler();
	virtual ~ItemHandoverFestoTwoFsmHandler();
private:
	typedef void (ContextItemHandoverFestoTwo::* fmptr) (uint32_t val);
	std::map<int,fmptr> m_eventsMap; // TODO initialisieren
	/*
	std::map<int,fmptr> m_eventsMap = {
				{START_SHORT, &ContextMachine::startShort},
				{START_LONG,  &ContextMachine::startLong},
				{RESET_LONG,  &ContextMachine::resetLong},
				{RESET_SHORT,  &ContextMachine::resetShort},
				{STOP_SHORT,  &ContextMachine::stopShort},
				{CALIBRATION,  &ContextMachine::calibration},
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
*/
	std::thread m_fsmHandlingThread;

	void fsmRoutine();
};

#endif /* SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ITEMHANDOVERFESTOTWOFSMHANDLER_H_ */
