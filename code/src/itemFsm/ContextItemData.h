/*
 * ContextItemData.h	
 *
 * Created on: 06.12.2024	
 * 		Author: LH
 * */
#ifndef SRC_ITEMFSM_CONTEXTITEMDATA_H_
#define SRC_ITEMFSM_CONTEXTITEMDATA_H_

#include "../Events.h"
#include <list>
class ContextItemData {
	public:
		ContextItemData();
		virtual ~ContextItemData();
		std::list<int> heightSensorSamples;
};
