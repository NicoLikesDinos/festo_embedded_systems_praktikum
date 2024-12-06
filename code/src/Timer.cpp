/*
 * timer.cpp
 *
 *  Created on: 06.12.2024
 *      Author: Nico
 */

#include "Timer.h"

#include <sys/dispatch.h>
#include <sys/neutrino.h>

Timer::Timer() :
 m_timerSetup(false), m_connectionId(-1) {
	// TODO Auto-generated constructor stub

}

Timer::~Timer() {
	// TODO Auto-generated destructor stub
}

timespec Timer::makeTimespec(int millisec) {
	timespec spec;
	spec.tv_sec = millisec / 1000;
	spec.tv_nsec = millisec * 1000000 - millisec / 1000;
	return spec;
}

void Timer::createTimer(int timerExpiredEventType, int timerExpiredEventValue) {
	SIGEV_PULSE_INIT (
		&m_sigEvent,
		m_connectionId,
		SIGEV_PULSE_PRIO_INHERIT,
		timerExpiredEventType,
		timerExpiredEventValue
	);
	
	if(timer_create(CLOCK_REALTIME, &m_sigEvent, &m_timerId) != 0) {
		perror("[Timer] creation failed");
		exit(EXIT_FAILURE);
	}

	m_timerSetup = true;
}

void Timer::deleteTimer() {
	if(timer_delete(m_timerId) != 0){
		perror("[Timer] Deleting timer failed");
		exit(EXIT_FAILURE);
	}

	m_timerSetup = false;
}

void Timer::set(int connectionId, int firstTimePeriodMS, int repeatingTimePeriodMS, int timerExpiredEventType, int timerExpiredEventValue) {
	m_connectionId = connectionId;

	if (m_timerSetup) {
		deleteTimer();
	}

	createTimer(timerExpiredEventType, timerExpiredEventValue);

	if (repeatingTimePeriodMS < 0) {
		repeatingTimePeriodMS = 0;
	}

	m_timer.it_value = makeTimespec(firstTimePeriodMS);
	m_timer.it_interval = makeTimespec(repeatingTimePeriodMS);

	if(timer_settime(m_timerId, 0 /*relative time*/, &m_timer, NULL) != 0) {
		perror("[Timer] Setting timer failed");
		exit(EXIT_FAILURE);
	}

	std::cout <<"[Timer] Timer started" << std::endl;
}

void Timer::stop() {
	if (m_timerSetup) {
		deleteTimer();
	}
}
