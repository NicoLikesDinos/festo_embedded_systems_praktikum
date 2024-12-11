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
