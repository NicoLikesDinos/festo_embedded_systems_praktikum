/*
 * global.h
 *
 *  Created on: 05.12.2024
 *      Author: Nico
 */

#ifndef SRC_GLOBAL_H_
#define SRC_GLOBAL_H_

#include <iostream>

extern bool g_isFesto1;
extern bool g_isFesto2;
extern int g_festoNumber;

struct CalibrationValues {
	uint32_t beltHeight;
	uint32_t itemHeight;
	uint32_t digitPerMillimeter;

	uint32_t minDistAtLb1;
	uint32_t maxDistAtLb1; //for festo2 only
	uint32_t minDistAtHs;
	uint32_t maxDistAtHs;
	uint32_t minDistAtLb2;
	uint32_t maxDistAtLb2;
	uint32_t differenceRail;
	uint32_t minDistMetal;
	uint32_t minDistAtLb3;
	uint32_t maxDistAtLb3;
	uint32_t itemLength;
	uint32_t maxDistanceAtLb4;

	uint32_t factor;
} extern g_calibrationValues;

#endif /* SRC_GLOBAL_H_ */
