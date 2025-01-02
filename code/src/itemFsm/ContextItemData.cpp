/*
 * ContextItemData.cpp
 *
 *  Created on: 09.12.2024
 *      Author: LH
 */

#include "ContextItemData.h"


ContextItemData::ContextItemData(MotorContext *motorContext, uint16_t itemID)
: m_itemId(itemID), m_motorContext(motorContext),
  m_startBeltCount(BELT_COUNT_UNKOWN),
  m_metalValue(false),
  m_itemType(ItemPayload::ITEM_TYPE_UNKNOWN),
  m_height(0),
  m_itemTypeValidated(ItemPayload::ITEM_TYPE_UNKNOWN)
{


}

ContextItemData::~ContextItemData() {
	// TODO Auto-generated destructor stub
}
