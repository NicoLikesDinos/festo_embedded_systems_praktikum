/*
 * timer.cpp
 *
 *  Created on: 06.12.2024
 *      Author: Nico
 */

#include "Timer.h"
#include "Events.h"

#include <sys/dispatch.h>
#include <sys/neutrino.h>

Timer::Timer() {
	// TODO Auto-generated constructor stub

}

Timer::~Timer() {
	// TODO Auto-generated destructor stub
}

timespec Timer::makeTimespec(int millisec) {
	timespec spec;
	spec.tv_sec = millisec / 1000;
	spec.tv_nsec = millisec * 1000000 - spec.tv_sec * 1000000000;
	return spec;
}

void Timer::createTimer() {
	SIGEV_PULSE_INIT (
		&m_sigEvent,
		m_connectionId,
		SIGEV_PULSE_PRIO_INHERIT,
		0,
		TIMER_EXPIRED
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

void Timer::set(int connectionId, int firstTimePeriod, int repeatingTimePeriod) {
	m_connectionId = connectionId;

	if (m_timerSetup) {
		deleteTimer();
	}

	createTimer();

	m_timer.it_value = makeTimespec(firstTimePeriod);
	m_timer.it_interval = makeTimespec(repeatingTimePeriod);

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
