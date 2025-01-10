/*
 *  ContextItemHandoverFestoTwo.cpp
 *
 *  Created on: 08.12.2024
 *  Author: Paul
 */

#include "ContextItemHandoverFestoTwo.h"
#include "itemHandoverFestoTwoFsmStates/PseudoStartStateItemHandoverFestoTwo.h"

ContextItemHandoverFestoTwo::ContextItemHandoverFestoTwo(ActionsItemHandoverFestoTwo *shared_action) : action(shared_action) {
    state = new PseudoStartStateItemHandoverFestoTwo();

    // all state pointer should be initialised now
    state->setData(&data);
    state->setAction(shared_action);

    // ready to go ...
    state->enterViaPseudoStart();  // Start state machine with initial transition
}

ContextItemHandoverFestoTwo::~ContextItemHandoverFestoTwo(){
    delete state;
}

void ContextItemHandoverFestoTwo::timerEvent(uint32_t val){
    state->timerEvent(val);
}

void ContextItemHandoverFestoTwo::estopClear(uint32_t val){
    state->estopClear(val);
}

void ContextItemHandoverFestoTwo::resetMachine(uint32_t val){
    state->resetMachine(val);
}

void ContextItemHandoverFestoTwo::leavingMsg(uint32_t val){
    state->leavingMsg(val);
}

void ContextItemHandoverFestoTwo::lb1(uint32_t val){
    state->lb1(val);
}

void ContextItemHandoverFestoTwo::extMtrSpdChange(uint32_t val){
    state->extMtrSpdChange(val);
}

void ContextItemHandoverFestoTwo::extItemData(uint32_t val){
    state->extItemData(val);
}

void ContextItemHandoverFestoTwo::errorClr(uint32_t val){
    state->errorClr(val);
}

void ContextItemHandoverFestoTwo::errorValidateDistance(uint32_t val){
    state->errorValidateDistance(val);
}

void ContextItemHandoverFestoTwo::errorItemLost(uint32_t val){
    state->errorItemLost(val);
}

void ContextItemHandoverFestoTwo::errorUnexpectedEvent(uint32_t val){
    state->errorUnexpectedEvent(val);
}

void ContextItemHandoverFestoTwo::errorSwitchedItem(uint32_t val){
    state->errorSwitchedItem(val);
}

void ContextItemHandoverFestoTwo::errorSorting(uint32_t val){
    state->errorSorting(val);
}

void ContextItemHandoverFestoTwo::errorStuckItem(uint32_t val){
    state->errorStuckItem(val);
}

void ContextItemHandoverFestoTwo::errorTooHigh(uint32_t val){
    state->errorTooHigh(val);
}

void ContextItemHandoverFestoTwo::running(uint32_t val){
    state->running(val);
}

void ContextItemHandoverFestoTwo::pause(uint32_t val){
    state->pause(val);
}
