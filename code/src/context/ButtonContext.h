/*
 * ButtonContext.h
 *
 *  Created on: 24.11.2024
 *      Author: Paul und Nico
 */

#ifndef SRC_BUTTONCONTEXT_H_
#define SRC_BUTTONCONTEXT_H_

#include "../DispatcherClient.h"
#include "../Events.h"

#include <vector>
#include <thread>
#include <chrono>

class ButtonContext : public DispatcherClient {
public:
	ButtonContext();
	virtual ~ButtonContext();

private:
	enum Button {
		START,
		STOP,
		RESET,
		BUTTON_COUNT
	};

	std::thread m_buttonHandlingThread;
	std::chrono::time_point<std::chrono::system_clock> m_buttonPressedTimestamps[BUTTON_COUNT];

	void handleButton(int button, int shortPressedEvent, int longPressedEvent, int value);
	void buttonHandlingRoutine();
};

#endif /* SRC_BUTTONCONTEXT_H_ */
