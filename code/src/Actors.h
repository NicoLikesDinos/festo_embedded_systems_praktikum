/*
 * Actors.h
 *
 *  Created on: 23.10.2024
 *      Author: Nico
 */

#ifndef SRC_ACTORS_H_
#define SRC_ACTORS_H_

#include <stdint.h>
#include <mutex>

class Actors {
public:
	Actors();
	virtual ~Actors();

	bool init();
	void update();

	void lightRedOn();
	void lightYellowOn();
	void lightGreenOn();
	void lightRedOff();
	void lightYellowOff();
	void lightGreenOff();

	void lampStartOn();
	void lampResetOn();
	void lampQ1On();
	void lampQ2On();
	void lampStartOff();
	void lampQ1Off();
	void lampQ2Off();
	void lampResetOff();

	void activateJunction();
	void deactivateJunction();

	void driveForward();
	void driveBackward();
	void driveForwardSlow();
	void driveBackwardSlow();
	void driveStop();

private:
	std::mutex m_mutex;

	uintptr_t m_mappedGPIO1;
	uintptr_t m_mappedGPIO2;

	uint32_t m_setSnapshotGPIO1;
	uint32_t m_setSnapshotGPIO2;

	uint32_t m_clearSnapshotGPIO1;
	uint32_t m_clearSnapshotGPIO2;

	void setBitGPIO1(char bit);
	void setBitGPIO2(char bit);
	void clearBitGPIO1(char bit);
	void clearBitGPIO2(char bit);
};

extern Actors* g_actors;

#endif /* SRC_ACTORS_H_ */
