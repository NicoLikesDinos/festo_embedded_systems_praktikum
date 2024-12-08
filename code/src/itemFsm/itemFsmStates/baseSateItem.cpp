/*
 * BaseStateItem.cpp
 *
 *  Created on: 06.12.2024
 *      Author: LH
 */

#include "BaseStateItem.h"

BaseStateItem::~BaseStateItem() {
}


void BaseStateItem::setData(ContextItemData *data){
    this->data = data;
}

void BaseStateItem::setAction(Actions *action){
    this->action = action;
}


void BaseStateItem::enterViaPseudoStart(){
    
    new(this) InitItem;
    enterByDefaultEntryPoint();   // Entry of initial state

}
