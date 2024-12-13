/*
 * ItemSequenceBase.cpp
 *
 *  Created on: 11.12.2024
 *      Author: ftnk1
 */

#include "ItemSequenceBase.h"

ItemSequenceBase::ItemSequenceBase(DispatcherClient *itemSequenceHandler){
	this->m_itemSequenceHandler = itemSequenceHandler;
	m_currentState = RUNNING;
	m_currentExpectedItem = B0;
}

ItemSequenceBase::~ItemSequenceBase(){

}

// * * * * * * "Actions" that are shared between festo1 and festo2
