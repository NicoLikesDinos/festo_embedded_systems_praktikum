/*
 *  ContextItemHandoverFestoOne.cpp
 *
 *  Created on: 08.12.2024
 *  Author: Paul
 */

#include "ContextItemHandoverFestoOne.h"

ContextItemHandoverFestOne::ContextItemHandoverFestOne(Actions *shared_action){
    state = new PseudoStartStateItemHandoverFestoOne();

    // all state pointer should be initialised now
    state->setData(&data);
    state->setAction(shared_action);

    // ready to go ...
    state->enterViaPseudoStart();  // Start state machine with initial transition
}

ContextItemHandoverFestOne::~ContextItemHandoverFestOne(){
    delete state;
}

void ContextItemHandoverFestOne::endBeltMsg(uint32_t val){
    state->endBeltMsg(val);
}

void ContextItemHandoverFestOne::estopClear(uint32_t val){
    state->estopClear(val);
}

void ContextItemHandoverFestOne::resetMachine(uint32_t val){
    state->resetMachine(val);
}

void ContextItemHandoverFestOne::extItemAck(uint32_t val){
    state->extItemAck(val);
}

void ContextItemHandoverFestOne::extItemRc(uint32_t val){
    state->extItemRc(val);
}

void ContextItemHandoverFestOne::extSyncBeltCont(uint32_t val){
    state->extSyncBeltCont(val);
}

void ContextItemHandoverFestOne::extSyncBeltStop(uint32_t val){
    state->extSyncBeltStop(val);
}

void ContextItemHandoverFestOne::extTransferLost(uint32_t val){
    state->extTransferLost(val);
}

void ContextItemHandoverFestOne::extTransferLost(uint32_t val){
    state->extTransferLost(val);
}