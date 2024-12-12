/*
 * ItemHandoverFestoOneFsmHandler.h
 *
 *  Created on: 10.12.2024
 *      Author: infwfn966
 */

#ifndef SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOONEFSM_ITEMHANDOVERFESTOONEFSMHANDLER_H_
#define SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOONEFSM_ITEMHANDOVERFESTOONEFSMHANDLER_H_

#include <thread>
#include "ActionsItemHandoverFestoOne.h"
#include "ContextItemHandoverFestoOne.h"
#include "../../DispatcherClient.h"
#include <map>

class ItemHandoverFestoOneFsmHandler : public DispatcherClient {
public:
	ItemHandoverFestoOneFsmHandler();
	virtual ~ItemHandoverFestoOneFsmHandler();
private:
	typedef void (ContextItemHandoverFestoOne::* fmptr) (uint32_t val);

	std::map<int,fmptr> m_eventsMap = {
				{END_BELT_MSG, &ContextItemHandoverFestoOne::endBeltMsg},
				{E_STOP_CLR, &ContextItemHandoverFestoOne::estopClear},
				{RESET_MACHINE, &ContextItemHandoverFestoOne::resetMachine},
				{MOTOR_SPEED_CHANGE, &ContextItemHandoverFestoOne::motorSpeedChange},
				{EXT_ITEM_ACK, &ContextItemHandoverFestoOne::extItemAck},
				{EXT_ITEM_RC, &ContextItemHandoverFestoOne::extItemRc},
				{EXT_SYNC_BELT_CONT,  &ContextItemHandoverFestoOne::extSyncBeltCont},
				{EXT_SYNC_BELT_STOP,  &ContextItemHandoverFestoOne::extSyncBeltStop},
				{EXT_TRANSFER_LOST,  &ContextItemHandoverFestoOne::extTransferLost}
		};

	std::thread m_fsmHandlingThread;

	void fsmRoutine();
};

#endif /* SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOONEFSM_ITEMHANDOVERFESTOONEFSMHANDLER_H_ */
