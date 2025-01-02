/*
 * ContextItemData.h	
 *
 * Created on: 06.12.2024	
 * 		Author: LH
 * */
#ifndef SRC_ITEMFSM_CONTEXTITEMDATA_H_
#define SRC_ITEMFSM_CONTEXTITEMDATA_H_

#define BELT_COUNT_UNKOWN 0

#include "../Events.h"
#include "../context/MotorContext.h"
#include <iostream>
#include <list>
#include <vector>

class ContextItemData {
	public:
		ContextItemData(MotorContext *motorContext, uint16_t itemID);
		virtual ~ContextItemData();

		uint16_t m_itemId;
		std::vector<int> m_heightSensorSamples;
		MotorContext *m_motorContext;
		uint32_t m_startBeltCount;
		bool m_metalValue;
		ItemPayload::ItemType m_itemType;
		ItemPayload::ItemType m_itemTypeFestoOne;
		ItemPayload::ItemType m_itemTypeValidated;
		uint8_t m_height;
		uint32_t m_startBeltCountInSensor;
};
#endif
