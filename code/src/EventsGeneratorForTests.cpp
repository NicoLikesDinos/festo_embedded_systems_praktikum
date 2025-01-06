/*
 * EventsGeneratorForTests.cpp
 *
 *  Created on: 04.01.2025
 *      Author: pfks9
 */

#include "EventsGeneratorForTests.h"

EventsGeneratorForTests::EventsGeneratorForTests() {


}

EventsGeneratorForTests::~EventsGeneratorForTests() {

}

void EventsGeneratorForTests::generateTestEvents(){

	sendEvent(START_BUTTON,1);
	LOG("[EventsGeneratorForTests] sent START_BUTTON , 1")
	usleep(1000*250);
	sendEvent(START_BUTTON,0);
	LOG("[EventsGeneratorForTests] sent START_BUTTON , 0")
	usleep(1000*2000);
	sendEvent(LB1,1);
	LOG("[EventsGeneratorForTests] sent LB1 , 1")
	usleep(1000*250);
	sendEvent(LB1,0);
	LOG("[EventsGeneratorForTests] sent LB1 , 0")
	sleep(2);
	sendEvent(HS_SAMPLE, 500);
	LOG("[EventsGeneratorForTests] sent HS_SAMPLE , 500")
	sleep(10);
	sendEvent(HS_SAMPLE, 3600);
	LOG("[EventsGeneratorForTests] sent HS_SAMPLE , 3600")



}
