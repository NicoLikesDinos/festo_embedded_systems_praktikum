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
		ContextItemData(MotorContext *motorContext);
		virtual ~ContextItemData();

		int m_itemId;
		MotorContext *m_motorContext;
		std::vector<int> m_heightSensorSamples;
		uint32_t m_minDistAtLB1;
		uint32_t m_minDistAtLB2;
		uint32_t m_maxDistAtLB2;
		uint32_t m_minDistAtLB3;
		uint32_t m_maxDistAtLB3;
		uint32_t m_itemLength;
		uint32_t m_minDistAtHS;
		uint32_t m_maxDistAtHS;


		

};
#endif
