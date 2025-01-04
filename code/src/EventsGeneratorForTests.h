/*
 * EventsGeneratorForTests.h
 *
 *  Created on: 04.01.2025
 *      Author: pfks9
 */

#ifndef SRC_EVENTSGENERATORFORTESTS_H_
#define SRC_EVENTSGENERATORFORTESTS_H_

#include "DispatcherClient.h"
#include "Events.h"
#include "util.h"
#include "global.h"

class EventsGeneratorForTests : public DispatcherClient{
public:
	EventsGeneratorForTests();
	virtual ~EventsGeneratorForTests();

	void generateTestEvents();
};

#endif /* TESTS_EVENTSGENERATORFORTESTS_H_ */
