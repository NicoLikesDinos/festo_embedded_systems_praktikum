/*
 * SubEstopMachine.h
 *
 *  Created on: 04.12.2024
 *      Author: pfks9
 */

#ifndef SRC_MACHINEFSM_ROOTFSMMACHINE_SUBESTOPMACHINE_H_
#define SRC_MACHINEFSM_ROOTFSMMACHINE_SUBESTOPMACHINE_H_

#include "BaseStateRootMachine.h"
#include "../../subFsmCommon/TriggerProcessingState.h"

class SubEstopMachine: public BaseStateRootMachine {
public:
    void enterByDefaultEntryPoint() override;
    void enterByConEstEntryPoint() override;
    void enterByExternalEstopEntryPoint() override;

    void leavingState() override;

    void handleDefaultExit(const TriggerProcessingState &handled) override;

    void entry() override;

    void connectionLost(uint32_t val) override;
    void extEstop(uint32_t val) override;
    void intEstop(uint32_t val) override;
    void extEstopReset(uint32_t val) override;
    void resetShort(uint32_t val) override;

    void timerEvent(uint32_t val) override;
};

#endif /* SRC_MACHINEFSM_ROOTFSMMACHINE_SUBESTOPMACHINE_H_ */
