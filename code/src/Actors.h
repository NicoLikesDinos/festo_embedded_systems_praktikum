/*
 * Actors.h
 *
 *  Created on: 23.10.2024
 *      Author: Nico
 */

#ifndef SRC_ACTORS_H_
#define SRC_ACTORS_H_

#include <stdint.h>

#define MAP_IO_SIZE 0x1000

#define GPIO_BANK_1 0x4804C000
#define GPIO_BANK_2 0x481AC000

#define GPIO_CLEAR 0x190
#define GPIO_SET 0x194

#define LIGHT_RED 16
#define LIGHT_YELLOW 17
#define LIGHT_GREEN 18

#define JUNCTION 19

#define DRIVE_FORWARD 12
#define DRIVE_BACKWARD 13
#define DRIVE_SLOW 14
#define DRIVE_STOP 15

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

	void activateJunction();
	void deactivateJunction();

	void driveForward();
	void driveBackward();
	void driveForwardSlow();
	void driveBackwardSlow();
	void driveStop();

private:
	uintptr_t m_mappedGPIO1;
	uintptr_t m_mappedGPIO2;

	uint32_t m_snapshotGPIO1;
	uint32_t m_snapshotGPIO2;

	void setBitGPIO1(char bit);
	void setBitGPIO2(char bit);
	void clearBitGPIO1(char bit);
	void clearBitGPIO2(char bit);
};

#endif /* SRC_ACTORS_H_ */
