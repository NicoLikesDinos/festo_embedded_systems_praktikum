/*
* Events.h
*
*  Created on: 14.11.2024
*      Author: Paul
*/

#ifndef EVENTS_H
#define EVENTS_H

#define CONTEXT_NAME_LB1 "LB1"
#define CONTEXT_NAME_LB2 "LB2"
#define CONTEXT_NAME_LB3 "LB3"
#define CONTEXT_NAME_LB4 "LB4"
// ... all context gns names here ... //

enum Event {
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
	START_BUTTON_PRESSED_SHORT,		// val: ignored
	STOP_BUTTON_PRESSED_SHORT,		// val: ignored
	RESET_BUTTON_PRESSED_SHORT,		// val: ignored
	START_BUTTON_PRESSED_LONG,		// val: ignored
	STOP_BUTTON_PRESSED_LONG,		// val: ignored
	RESET_BUTTON_PRESSED_LONG,		// val: ignored
	SUBSCRIBE,						// val: channel_id
	UNSUBSCRIBE,					// val: channel_id
	SORTING_REQUEST,				// val: on F1: 0-7 WS-type - on F2: both 0-7 WS-types and WS-ID
	HS_SAMPLING_RATE,				// val: rate in Hz
	HS_SAMPLE,						// val: ADC value
	MESSAGE_INIT_PIECE,				// val: struct item values
	END_SLIDE_MSG,					// val: item values
	END_BELT_MSG,					// val: item values
	REQUEST_BELT_SPEED,				// val: WS_ID, requested speed / unregister
	SORTING_ANSWER,					// val: 0 false - val: 1 true
	ERROR_CLR,						// val: ERROR_CODE
	ERROR_VALIDATE_DISTANCE,
	ERROR_PIECE_LOST,				// val: position + WS_ID
	ERROR_UNEXPECTED_EVENT,			// val: pos
	ERROR_SWITCHED_ITEM,			// val: pos
	ERROR_SORTING,
	ERROR_STUCK_ITEM,				// val: WS_ID
	ERROR_TOO_HIGH,

	KILL_THREAD,

	EVENT_COUNT,
};

#endif
