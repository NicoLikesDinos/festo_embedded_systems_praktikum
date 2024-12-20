/*
 * ItemSequenceBase.cpp
 *
 *  Created on: 11.12.2024
 *      Author: ftnk1
 */

#include "ItemSequenceBase.h"


ItemSequenceBase::ItemSequenceBase(DispatcherClient *itemSequenceHandler, MotorContext *motorContext){
	this->m_itemSequenceHandler = itemSequenceHandler;
	m_currentState = IT_SQ_ST_RUNNING;
	m_currentExpectedItemFesto1 = B0;
	m_nextSortingAnswerItemData = SORTING_ANSWER_CONSUMED;
	m_MotorContext = motorContext;
	m_expectedAtEndFesto2 = B0;
	m_warningPresent = false;
}


ItemSequenceBase::~ItemSequenceBase(){

}

// * * * * * * "Actions" that are shared between festo1 and festo2
