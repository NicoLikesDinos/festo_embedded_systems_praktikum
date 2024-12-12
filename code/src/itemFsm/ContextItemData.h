/*
 * ContextItemData.h	
 *
 * Created on: 06.12.2024	
 * 		Author: LH
 * */
#ifndef SRC_ITEMFSM_CONTEXTITEMDATA_H_
#define SRC_ITEMFSM_CONTEXTITEMDATA_H_

#include "../Events.h"
#include "../context/MotorContext.h"
#include <iostream>
#include <list>
#include <vector>

class ContextItemData {
	public:
		ContextItemData();
		virtual ~ContextItemData();

		int m_itemId;
		std::vector<int> m_heightSensorSamples;
		
		uint32_t m_startBeltCount;
};
#endif
