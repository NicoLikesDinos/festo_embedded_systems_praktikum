/*
 * ButtonContext.cpp
 *
 *  Created on: 24.11.2024
 *      Author: Nico
 */

#include "ButtonContext.h"

#define BUTTON_RELEASED 0
#define BUTTON_PRESSED 1

#define LONG_PRESS_SECONDS 2

#define SHORT_PRESS_VALUE 0
#define LONG_PRESS_VALUE 1

ButtonContext::ButtonContext() {
	for (auto& timestamp : m_buttonPressedTimestamps) {
		timestamp = std::chrono::system_clock::time_point::min();
	}
	m_buttonHandlingThread = std::thread(&ButtonContext::buttonHandlingRoutine, this);
}

ButtonContext::~ButtonContext() {
	kill();
	m_buttonHandlingThread.join();
}

void ButtonContext::handleButton(int button, int shortPressedEvent, int longPressedEvent, int value) {
	if (value == BUTTON_PRESSED) {
		m_buttonPressedTimestamps[button] = std::chrono::system_clock::now();
	}
	else if (value == BUTTON_RELEASED) {
		if (m_buttonPressedTimestamps[button] == std::chrono::system_clock::time_point::min()) {
			return;
		}

		auto stopTime = std::chrono::system_clock::now();
		auto periode = std::chrono::duration_cast<std::chrono::seconds>(stopTime - m_buttonPressedTimestamps[button]).count();

		if (periode < LONG_PRESS_SECONDS) {
			sendEvent(shortPressedEvent, SHORT_PRESS_VALUE);
		}
		else {
			sendEvent(longPressedEvent, LONG_PRESS_VALUE);
		}

		m_buttonPressedTimestamps[button] = std::chrono::system_clock::time_point::min();
	}
}

void ButtonContext::buttonHandlingRoutine() {
	while (true) {
		DispatcherClient::Event event = listen();

		if (event.type == KILL_THREAD) {
			return;
		}

		switch (event.type) {
		case START_BUTTON:
			handleButton(START, START_BUTTON_PRESSED_SHORT, START_BUTTON_PRESSED_LONG, event.value);
			break;
		case STOP_BUTTON:
			handleButton(STOP, STOP_BUTTON_PRESSED_SHORT, STOP_BUTTON_PRESSED_LONG, event.value);
			break;
		case RESET_BUTTON:
			handleButton(RESET, RESET_BUTTON_PRESSED_SHORT, RESET_BUTTON_PRESSED_LONG, event.value);
			break;
		default:
			break;
		}
	}
}
