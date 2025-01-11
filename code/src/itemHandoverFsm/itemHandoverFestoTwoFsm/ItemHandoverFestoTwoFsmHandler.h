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
#include "../../Context/MotorContext.h"
#include <map>
#include "ActionsItemHandoverFestoTwo.h"
#include "ContextItemHandoverFestoTwo.h"

class ItemHandoverFestoTwoFsmHandler : public DispatcherClient {
public:
	ItemHandoverFestoTwoFsmHandler(MotorContext *motorContext);
	virtual ~ItemHandoverFestoTwoFsmHandler();
private:
	typedef void (ContextItemHandoverFestoTwo::* fmptr) (uint32_t val);

	MotorContext *m_motorContext = nullptr;

	std::map<int,fmptr> m_eventsMap = {
				{E_STOP_CLR, &ContextItemHandoverFestoTwo::estopClear},
				{RESET_MACHINE,  &ContextItemHandoverFestoTwo::resetMachine},
				{LEAVING_MSG,  &ContextItemHandoverFestoTwo::leavingMsg},
				{LB1,  &ContextItemHandoverFestoTwo::lb1},
				{EXT_MTR_SPD_CHANGE,  &ContextItemHandoverFestoTwo::extMtrSpdChange},
				{EXT_ITEM_DATA,  &ContextItemHandoverFestoTwo::extItemData},
				{ERROR_CLR,  &ContextItemHandoverFestoTwo::errorClr},
				{ERROR_VALIDATE_DISTANCE,  &ContextItemHandoverFestoTwo::errorValidateDistance},
				{ERROR_ITEM_LOST,  &ContextItemHandoverFestoTwo::errorItemLost},
				{ERROR_UNEXPECTED_EVENT,  &ContextItemHandoverFestoTwo::errorUnexpectedEvent},
				{ERROR_SWITCHED_ITEM,  &ContextItemHandoverFestoTwo::errorSwitchedItem},
				{ERROR_SORTING,  &ContextItemHandoverFestoTwo::errorSorting},
				{ERROR_STUCK_ITEM,  &ContextItemHandoverFestoTwo::errorStuckItem},
				{ERROR_TOO_HIGH,  &ContextItemHandoverFestoTwo::errorTooHigh},
				{RUNNING,  &ContextItemHandoverFestoTwo::running},
				{PAUSE,  &ContextItemHandoverFestoTwo::pause},
				{STD_TIMER_EXPIRED, &ContextItemHandoverFestoTwo::timerEvent}
		};

	std::thread m_fsmHandlingThread;

	void fsmRoutine();
};

#endif /* SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOTWOFSM_ITEMHANDOVERFESTOTWOFSMHANDLER_H_ */
