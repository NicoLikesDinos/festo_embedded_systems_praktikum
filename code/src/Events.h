/*
* Events.h
*
*  Created on: 14.11.2024
*      Author: Paul
*/

#ifndef EVENTS_H
#define EVENTS_H

#define ISR_MSG 0                   // InterruptEvent
#define LB1 1                       // val: 0 not interrupted - val: 1 interrupted
#define LB2 2                       // val: 0 not interrupted - val: 1 interrupted
#define LB3 3                       // val: 0 not interrupted - val: 1 interrupted
#define LB4 4                       // val: 0 not interrupted - val: 1 interrupted
#define METAL 5                     // val: 0 no metal - val: 1 metal
#define JUNCTION_SENSOR 6           // val: 0 discard WS - val: 1 keep WS
#define E_STOP 7                    // val: 0 event gone - val: 1 event raised
#define START_BUTTON 8              // val: 0 not pressed - val: 1 pressed
#define STOP_BUTTON 9               // val: 0 not pressed - val: 1 pressed
#define RESET_BUTTON 10             // val: 0 not pressed - val: 1 pressed
#define SUBSCRIBE 11                // val: channel_id
#define UNSUBSCRIBE 12              // val: channel_id
#define SORTING_REQUEST 13          // val: on F1: 0-7 WS-type - on F2: both 0-7 WS-types and WS-ID
#define HS_SAMPLING_RATE 14         // val: rate in Hz
#define HS_SAMPLE 15                // val: ADC value
#define ERROR_PIECE_LOST 16         // val: position + WS_ID
#define ERROR_UNEXPECTED_EVENT 17   // val: pos
#define ERROR_SWITCHED_ITEM 18      // val: pos
#define ERROR_SORTING 19
#define ERROR_STUCK_ITEM 20         // val: WS_ID
#define ERROR_TOO_HIGH 21
#define MESSAGE_INIT_PIECE 22       // val: struct item values
#define END_SLIDE_MSG 23            // val: item values
#define END_BELT_MSG 24             // val: item values
#define REQUEST_BELT_SPEED 25       // val: WS_ID, requested speed / unregister
#define ERROR_CLR 26                // val: ERROR_CODE
#define SORTING_ANSWER 27           // val: 0 false - val: 1 true
#define ERROR_VALIDATE_DISTANCE 28
#define START_BUTTON_PRESSED 29		// val: 0 short press - val: 1 long press
#define STOP_BUTTON_PRESSED 30		// val: 0 short press - val: 1 long press
#define RESET_BUTTON_PRESSED 31		// val: 0 short press - val: 1 long press

#define KILL_THREAD 63              // kill thread

#endif
