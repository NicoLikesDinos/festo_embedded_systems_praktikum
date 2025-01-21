/*
 * util.h
 *
 *  Created on: 21.11.2024
 *      Author: Nico
 */

#ifndef SRC_UTIL_H_
#define SRC_UTIL_H_

#include <mutex>

//
// hier können mehr nützliche funktionen geschrieben werden, die in mehreren klassen benutzt werden.
//

extern std::mutex g_logMutex;

#define LOG_LEVEL 0

// example: LOG("Hallo das ist mein test log. i = " << i)
#define LOG(msg) \
	/*g_logMutex.lock(); std::cout << msg << "\t\t(" __FILE__ ")" << std::endl; g_logMutex.unlock(); */

#define OUTPUT(msg) \
	g_logMutex.lock(); std::cout << msg << std::endl; g_logMutex.unlock();


// example: LOG("Hallo das ist mein test log. i = " << i, 3)
#define LOG_L(msg, level) \
	if (level >= LOG_LEVEL) LOG(msg);

// example: LOG("Hallo das ist mein test log. i = " << i)
#define GUI_OUTPUT(msg) \
	g_logMutex.lock(); std::cerr << msg << std::endl; g_logMutex.unlock();

/**
 * @brief This function checks if value is within tolerance of the expected value
 */
template<typename T>
bool isInToleranceAbs(T value, T expected, T positiveTolerance, T negativeTolerance) {
	return expected - negativeTolerance < value && value < expected + positiveTolerance;
}

/**
 * @brief This function checks if value is within tolerance of the expected value. Tolerance is given as a fraction of expected (0.f to 1.f)
 */
template<typename T>
bool isInToleranceRel(T value, T expected, float positiveTolerancePercentage, float negativeTolerancePercentage) {
	// hier caste ich den value zu float um ihn dann mit dem prozent wert zu multiplizieren. nicht so schön aber T wird wahrscheinlich immer nur ein int sein
	return isInToleranceAbs(value, expected, (T)((float)expected * positiveTolerancePercentage), (T)((float)expected * negativeTolerancePercentage));
}

/**
 * @brief This function wraps MsgReceivePulse and reacts to system messages internally. Application messages are returned in void* pulse.
 */
bool receiveAppPulse(int chid, void* pulse, int pulseSize, struct _msg_info* msgInfo, int sleepTime = 0);

const char* sysPulseCodeToString(int code);

bool readCalibrationData();

bool writeCalibrationData();

bool writeInvalidCalibrationData();

#endif /* SRC_UTIL_H_ */
