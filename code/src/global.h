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

extern uint16_t g_itemHandoverFsmId;
extern uint16_t g_itemSequenceFsmId;
extern uint16_t g_machineFsmId;
extern uint16_t g_calibrationFsmId;
extern uint16_t g_motorContextId;

extern uint16_t g_maxItemId;

struct CalibrationValues {
	uint32_t beltHeight = 3640;
	uint32_t itemHeight;
	uint32_t digitPerMillimeter;

	uint32_t itemLength =  85;	//Belt Count

	uint32_t factor; 			// Belt speed, fast is factor times faster than slow

	uint32_t minDistAtLb1;		//for festo2 only - relative to LB3 festo1
	uint32_t maxDistAtLb1; 		//for festo2 only - relative to LB3 festo1
	uint32_t minDistLeaveLb1;	//for festo2 only - relative to LB3 festo1
	uint32_t maxDistLeaveLb1;	//for festo2 only - relative to LB3 festo1

	uint32_t differenceRail;	//max difference during calibration

	uint32_t minDistAtHs;		//all values from here are relative to LB1Free
	uint32_t maxDistAtHs;
	uint32_t minDistLeaveHs;
	uint32_t maxDistLeaveHs;


	uint32_t minDistAtMetal;
	uint32_t maxDistAtMetal;
	uint32_t minDistLeaveMetal;
	uint32_t maxDistLeaveMetal;

	uint32_t minDistAtLb2;
	uint32_t maxDistAtLb2;
	uint32_t minDistLeaveLb2;
	uint32_t maxDistLeaveLb2;

	uint32_t minDistAtLb3;
	uint32_t maxDistAtLb3;
	uint32_t minDistLeaveLb3;
	uint32_t maxDistLeaveLb3;

	uint32_t minDistAtLb4;
	uint32_t maxDistAtLb4;
	uint32_t minDistLeaveLb4;
	uint32_t maxDistLeaveLb4;


} extern g_calibrationValues;

#endif /* SRC_GLOBAL_H_ */
