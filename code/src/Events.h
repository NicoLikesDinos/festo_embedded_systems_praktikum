/*
 * Events.h
 *
 *  Created on: 14.11.2024
 *      Author: Paul
 */
#define IS_SYSTEM_MESSAGE(code) (code < _PULSE_CODE_MINAVAIL || code > _PULSE_CODE_MAXAVAIL)

#define ISR_MSG 0           // InterruptEvent
#define LS1 1               // val: 0 not interrupted - val: 1 interrupted
#define LS2 2               // val: 0 not interrupted - val: 1 interrupted
#define LS3 3               // val: 0 not interrupted - val: 1 interrupted
#define LS4 4               // val: 0 not interrupted - val: 1 interrupted
#define METAL 5             // val: 0 no metal - val: 1 metal
#define JUNCTION_SENSOR 6   // val: 0 discard WS - val: 1 keep WS
#define E_STOP 7            // val: 0 event gone - val: 1 event raised
#define START_BUTTON 8      // val: 0 not pressed - val: 1 pressed
#define STOP_BUTTON 9       // val: 0 not pressed - val: 1 pressed
#define RESET_BUTTON 10     // val: 0 not pressed - val: 1 pressed
#define SUBSCRIBE 11        // val: channel_id
#define UNSUBSCRIBE 12      // val: channel_id
#define SORTING_REQUEST 13  // val: on F1: 0-7 WS-type - on F2: both 0-7 WS-types and WS-ID
#define KILL_THREAD 63      // kill thread

