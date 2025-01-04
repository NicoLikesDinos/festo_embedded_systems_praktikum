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
	sendEvent(LB1, 1);
	usleep(1000*250);
	sendEvent(LB1,0);
}
