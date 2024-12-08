/*
 * SubBaseStateOperationError.h
 *
 *  Created on: 04.12.2024
 *      Author: pfks9
 */

#ifndef SRC_MACHINEFSM_SUBFSMOPERATIONERROR_SUBBASESTATEOPERATIONERROR_H_
#define SRC_MACHINEFSM_SUBFSMOPERATIONERROR_SUBBASESTATEOPERATIONERROR_H_

#include <iostream>
#include "../../Events.h"
#include "../ActionsMachine.h"
#include "../ContextMachineData.h"
#include"../../subFsmCommon/TriggerProcessingState.h"

class SubBaseStateOperationError {

protected:
    ContextMachineData *data;
    ActionsMachine *action;

public:
	SubBaseStateOperationError();
	virtual ~SubBaseStateOperationError();

    virtual void initSubStateMachines(){};
    void setData(ContextMachineData *data){this->data = data;};
    void setAction(ActionsMachine *action){this->action = action;};

    virtual bool isPseudoStartState(){return false;};
    virtual bool isPseudoEndState(){return false;};

    virtual void enterByDefaultEntryPoint(){entry();};

    virtual void leavingState(){exit();};

    virtual void enterViaPseudoStart(uint32_t val);

    virtual void entry(){};
    virtual void exit(){};

    virtual TriggerProcessingState startLong(uint32_t val){return TriggerProcessingState::pending;};
    virtual TriggerProcessingState startShort(uint32_t val){return TriggerProcessingState::pending;};
    virtual TriggerProcessingState errorItemLost(uint32_t val){return TriggerProcessingState::pending;};
    virtual TriggerProcessingState errorUnexpectedEvent(uint32_t val){return TriggerProcessingState::pending;};
    virtual TriggerProcessingState errorSwitchedItem(uint32_t val){return TriggerProcessingState::pending;};
    virtual TriggerProcessingState errorSorting(uint32_t val){return TriggerProcessingState::pending;};
    virtual TriggerProcessingState errorStuckItem(uint32_t val){return TriggerProcessingState::pending;};
    virtual TriggerProcessingState errorTooHigh(uint32_t val){return TriggerProcessingState::pending;};
    virtual TriggerProcessingState stopShort(uint32_t val){return TriggerProcessingState::pending;};
    virtual TriggerProcessingState resetLong(uint32_t val){return TriggerProcessingState::pending;};
    virtual TriggerProcessingState resetShort(uint32_t val){return TriggerProcessingState::pending;};
    virtual TriggerProcessingState connectionLost(uint32_t val){return TriggerProcessingState::pending;};
    virtual TriggerProcessingState connectionEst(uint32_t val){return TriggerProcessingState::pending;};

    virtual TriggerProcessingState intEstop(uint32_t val){return TriggerProcessingState::pending;};
    virtual TriggerProcessingState extEstop(uint32_t val){return TriggerProcessingState::pending;};
    virtual TriggerProcessingState extEstopReset(uint32_t val){return TriggerProcessingState::pending;};

    virtual TriggerProcessingState timerEvent(uint32_t val){return TriggerProcessingState::pending;};
};

#endif /* SRC_MACHINEFSM_SUBFSMOPERATIONERROR_SUBBASESTATEOPERATIONERROR_H_ */
