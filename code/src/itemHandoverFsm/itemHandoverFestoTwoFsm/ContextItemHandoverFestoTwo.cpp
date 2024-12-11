/*
 *  ContextItemHandoverFestoOne.cpp
 *
 *  Created on: 08.12.2024
 *  Author: Paul
 */

#include "ContextItemHandoverFestoTwo.h"

//#include "../itemHandoverFestoOneFsmStates/PseudoStartStateItemHandoverFestoOne.h"
#include "../itemHandoverFestoOneFsm/itemHandoverFestoOneFsmStates/PseudoStartStateItemHandoverFestoOne.h"
ContextItemHandoverFestoOne::ContextItemHandoverFestoOne(ActionsItemHandoverFestoOne *shared_action) : action(shared_action) {
    state = new PseudoStartStateItemHandoverFestoOne();

    // all state pointer should be initialised now
    state->setData(&data);
    state->setAction(shared_action);

    // ready to go ...
    state->enterViaPseudoStart();  // Start state machine with initial transition
}

ContextItemHandoverFestoOne::~ContextItemHandoverFestoOne(){
    delete state;
}

void ContextItemHandoverFestoOne::endBeltMsg(uint32_t val){
    state->endBeltMsg(val);
}

void ContextItemHandoverFestoOne::estopClear(uint32_t val){
    state->estopClear(val);
}

void ContextItemHandoverFestoOne::resetMachine(uint32_t val){
    state->resetMachine(val);
}

void ContextItemHandoverFestoOne::motorSpeedChange(uint32_t val){
    state->motorSpeedChange(val);
}

void ContextItemHandoverFestoOne::extItemAck(uint32_t val){
    state->extItemAck(val);
}

void ContextItemHandoverFestoOne::extItemRc(uint32_t val){
    state->extItemRc(val);
}

void ContextItemHandoverFestoOne::extSyncBeltCont(uint32_t val){
    state->extSyncBeltCont(val);
}

void ContextItemHandoverFestoOne::extSyncBeltStop(uint32_t val){
    state->extSyncBeltStop(val);
}

void ContextItemHandoverFestoOne::extTransferLost(uint32_t val){
    state->extTransferLost(val);
}
