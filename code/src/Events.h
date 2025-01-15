/*
* Events.h
*
*  Created on: 14.11.2024
*      Author: Paul
*/

#ifndef EVENTS_H
#define EVENTS_H

#include <iostream>

#define CONTEXT_NAME_LB1 "LB1"
#define CONTEXT_NAME_LB2 "LB2"
#define CONTEXT_NAME_LB3 "LB3"
#define CONTEXT_NAME_LB4 "LB4"
#define INVALID_ITEM_ID 65530
// ... all context gns names here ... //

enum InternalEvent {
	INTERNAL_EVENT_START = -1,

	START_SHORT,					// val: ignored
	STOP_SHORT,						// val: ignored
	RESET_SHORT,					// val: ignored
	START_LONG,						// val: ignored
	STOP_LONG,						// val: ignored
	RESET_LONG,						// val: ignored
	HS_SAMPLING_RATE,				// val: rate in Hz
	HS_SAMPLE,						// val: ADC value
	HS_RAW_DATA_MODE,				// val: 0 stop sending raw data - 1 start sending raw data
	MESSAGE_INIT_ITEM,				// val: struct item values
	END_SLIDE_MSG,					// val: item values
	END_BELT_MSG,					// val: item values
	REQUEST_BELT_SPEED,				// val: WS_ID, requested speed / unregiste
	SORTING_REQUEST,				// val: on F1: 0-7 WS-type - on F2: both 0-7 WS-types and WS-IDrF
	SORTING_ANSWER,					// val: 0 muss raus - val: 1 darf durch
	CONNECTION_LOST,
	CONNECTION_EST,
	E_STOP_CLR,
	LEAVING_MSG,					// val: itempayload
	SET_LIGHT,						// val: light setting (enum - LightContext.h)
	MOTOR_SPEED_CHANGE,				// val: enum BeltSpeed 
	CALIBRATE_FLIPPER,
	SLIDE_WARNIG,					// val 1 : slide full, val 0 slide not full anymore

	INTERNAL_EVENT_END
};

enum HalEvents {
	HAL_EVENT_START = INTERNAL_EVENT_END - 1,

	ISR_MSG,						// InterruptEvent
	LB1,							// val: 0 not interrupted - val: 1 interrupted
	LB2,							// val: 0 not interrupted - val: 1 interrupted
	LB3,							// val: 0 not interrupted - val: 1 interrupted
	LB4,							// val: 0 not interrupted - val: 1 interrupted
	METAL,							// val: 0 no metal - val: 1 metal
	JUNCTION_SENSOR,				// val: 0 discard WS - val: 1 keep WS
	E_STOP,							// val: 0 event gone - val: 1 event raised
	START_BUTTON,					// val: 0 not pressed - val: 1 pressed
	STOP_BUTTON,					// val: 0 not pressed - val: 1 pressed
	RESET_BUTTON,					// val: 0 not pressed - val: 1 pressed

	HAL_EVENT_END
};

enum ErrorEvents {
	ERROR_EVENT_START = HAL_EVENT_END - 1,

	ERROR_CLR,						// val: ERROR_CODE
	ERROR_VALIDATE_DISTANCE,
	ERROR_ITEM_LOST,				// val: position + WS_ID
	ERROR_UNEXPECTED_EVENT,			// val: pos
	ERROR_SWITCHED_ITEM,			// val: pos
	ERROR_SORTING,
	ERROR_STUCK_ITEM,				// val: WS_ID
	ERROR_TOO_HIGH,

	ERROR_EVENT_END
};

enum ExternalEvents {
	EXTERNAL_EVENT_START = ERROR_EVENT_END - 1,

	TEST_EXT,
	EXT_MTR_SPD_CHANGE,				// val: enum Beltspeed
	EXT_ERRASE_CURRENT_ITEM,		// val: itempayload
	EXT_UPDATE_END,
	EXT_ITEM_RC,
	EXT_SYNC_BELT_STOP,
	EXT_SYNC_BELT_CONT,
	EXT_TRANSFER_LOST,
	EXT_ITEM_ACK,
	EXT_ESTOP_RESET,
	EXT_ESTOP,
	EXT_ITEM_DATA,
	EXT_CALIBRATION,
	EXT_LB1,						//needed for Calibration
	EXT_LB3,						//needed for Calibration
	EXT_CHECK_CON,
	EXT_RESET,

	EXTERNAL_EVENT_END
};

enum ControlEvent {
	CONTROL_EVENT_START = EXTERNAL_EVENT_END - 1,

	RESET_MACHINE,
	SUBSCRIBE,						// val: channel_id
	UNSUBSCRIBE,					// val: channel_id
	NEW_ITEM,
	DELETE_ITEM,
	DELETE_ALL_ITEMS,
	RUNNING,
	PAUSE,
	CALIBRATION,					// val: 0 calibration done - val: 1 start calibration
	KILL_THREAD,
	STD_TIMER_EXPIRED,
	IN_SENSOR_TIMER,
	TIMER_EVENT_CONCHECK,
	TIMER_EVENT_CONCHECK_WAIT_TIMEOUT,
	TIMER_EVENT_FLIPPER_KILL_TIMER,
	SORTER,							// val 0 : sort next out, val 1 : pass
	CONTROL_EVENT_END
};

struct MessagePrototypePayload {
	// used to convert payload to int for sendEvent()
	operator int() {
		return *(int*)this;
	}
};

struct ErrorPayload : public MessagePrototypePayload {
	enum Positions : uint16_t {
		UNKNOWN,
		LB1,
		LB2,
		LB3,
		LB4,
		HEIGHT_SENSOR,
		METAL_DETECTOR,
		MAX_VAL_POSITIONS
	};
	ErrorPayload()
	: itemID(INVALID_ITEM_ID), position(UNKNOWN) {}
	ErrorPayload(uint32_t val){
		*this = *(ErrorPayload*)(&val);
	}
	uint16_t itemID;
	Positions position;
};

struct BeltSpeedMessage : public MessagePrototypePayload {
	enum BeltSpeed : uint16_t {
		UNREGISTER = 0xFFFF,
		STOP = 0,
		SLOW = 1,
		FAST = 2
	};

	BeltSpeedMessage(uint16_t itemId, BeltSpeed speed)
	: itemId(itemId), speed(speed) { }

	uint16_t itemId;
	BeltSpeed speed;
	
};

struct ItemPayload : public MessagePrototypePayload {
	enum ItemType : uint8_t {
		ITEM_TYPE_BINARY_0 = 0,
		ITEM_TYPE_BINARY_1,
		ITEM_TYPE_BINARY_2,
		ITEM_TYPE_BINARY_3,
		ITEM_TYPE_BINARY_4,
		ITEM_TYPE_BINARY_5,
		ITEM_TYPE_BINARY_6,
		ITEM_TYPE_BINARY_7,
		ITEM_TYPE_FLAT,
		ITEM_TYPE_HIGH_W_HOLE_W_METAL,
		ITEM_TYPE_HIGH_W_HOLE_NO_METAL,
		ITEM_TYPE_HIGH_NO_HOLE_NO_METAL,
		ITEM_TYPE_MISMATCH,
		ITEM_TYPE_MISMATCH_BINARY,
		ITEM_TYPE_MISMATCH_BINARY_EVEN,
		ITEM_TYPE_MISMATCH_BINARY_ODD,
		ITEM_TYPE_UNKNOWN
	};

	ItemPayload(uint16_t itemId, ItemType itemType, uint8_t height)
	: itemId(itemId), itemType(itemType), height(height) { }

	uint16_t itemId;
	ItemType itemType;
	uint8_t height;
};

#endif
