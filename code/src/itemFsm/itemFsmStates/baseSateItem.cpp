/*
 * BaseStateItem.cpp
 *
 *  Created on: 06.12.2024
 *      Author: LH
 */

#include "BaseStateItem.h"
#include "InitItem.h"

#include "../ContextItemData.h"
#include "../ActionsItem.h"


BaseStateItem::~BaseStateItem() {
	action->unregisterFromAll(data->m_itemId);

}


void BaseStateItem::setData(ContextItemData *data){
    this->data = data;
}

void BaseStateItem::setAction(ActionsItem *action){
    this->action = action;
}


void BaseStateItem::enterViaPseudoStart(){
    
    new(this) InitItem;
    enterByDefaultEntryPoint();   // Entry of initial state

}
