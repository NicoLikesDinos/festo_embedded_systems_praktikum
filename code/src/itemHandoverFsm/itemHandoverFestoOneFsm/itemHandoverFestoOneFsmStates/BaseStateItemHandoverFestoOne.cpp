/*
 *  BaseStateItemHandoverFestoOne.cpp
 *
 *  Created on: 09.12.2024
 *  Author: Paul
 */

#include "BaseStateItemHandoverFestoOne.h"
#include "IdleItemHandoverFestoOne.h"

BaseStateItemHandoverFestoOne::~BaseStateItemHandoverFestoOne() {
}

void BaseStateItemHandoverFestoOne::setData(ContextItemHandoverDataFestoOne *data){
    this->data = data;
}

void BaseStateItemHandoverFestoOne::setAction(ActionsItemHandoverFestoOne *action){
    this->action = action;
}

void BaseStateItemHandoverFestoOne::enterViaPseudoStart(){
    //hier ggf auf Data ebene etwas initial setzen
    new(this) IdleItemHandoverFestoOne;
    enterByDefaultEntryPoint();   // Entry of initial state

}
