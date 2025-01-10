/*
 *  BaseStateItemHandoverFestoTwo.cpp
 *
 *  Created on: 11.12.2024
 *  Author: Paul
 */

#include "BaseStateItemHandoverFestoTwo.h"
#include "IdleItemHandoverFestoTwo.h"

BaseStateItemHandoverFestoTwo::~BaseStateItemHandoverFestoTwo() {
}

void BaseStateItemHandoverFestoTwo::setData(ContextItemHandoverDataFestoTwo *data){
    this->data = data;
}

void BaseStateItemHandoverFestoTwo::setAction(ActionsItemHandoverFestoTwo *action){
    this->action = action;
}

void BaseStateItemHandoverFestoTwo::enterViaPseudoStart(){
    //hier ggf auf Data ebene etwas initial setzen
    new(this) IdleItemHandoverFestoTwo;
    enterByDefaultEntryPoint();   // Entry of initial state

}

void BaseStateItemHandoverFestoTwo::estopClear(uint32_t val){
    leavingState();
    data->running = false;
    new(this) IdleItemHandoverFestoTwo;
    enterByDefaultEntryPoint(); 
}

void BaseStateItemHandoverFestoTwo::resetMachine(uint32_t val){
    leavingState();
    data->running = false;
    new(this) IdleItemHandoverFestoTwo;
    enterByDefaultEntryPoint(); 
}

void BaseStateItemHandoverFestoTwo::running(uint32_t val){
    data->running = true;
}

void BaseStateItemHandoverFestoTwo::pause(uint32_t val){
    data->running = false;
}
