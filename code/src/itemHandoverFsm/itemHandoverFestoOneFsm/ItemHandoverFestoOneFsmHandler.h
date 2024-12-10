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

class ItemHandoverFestoOneFsmHandler : public DispatcherClient {
public:
	ItemHandoverFestoOneFsmHandler();
	virtual ~ItemHandoverFestoOneFsmHandler();
private:
	ContextItemHandoverFestoOne m_context;
	ActionsItemHandoverFestoOne *m_action;

	std::thread fsmHandlingRoutine;

	void fsmRoutine();
	void initAction();
};

#endif /* SRC_ITEMHANDOVERFSM_ITEMHANDOVERFESTOONEFSM_ITEMHANDOVERFESTOONEFSMHANDLER_H_ */
