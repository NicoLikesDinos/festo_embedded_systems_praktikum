/*
 * SubPseudoStartStateEstop.h
 *
 *  Created on: 06.12.2024
 *      Author: pfks9
 */

#ifndef SRC_MACHINEFSM_SUBFSMESTOP_SUBPSEUDOSTARTSTATEESTOP_H_
#define SRC_MACHINEFSM_SUBFSMESTOP_SUBPSEUDOSTARTSTATEESTOP_H_

#include "SubBaseStateEstop.h"

class SubPseudoStartStateEstop: public SubBaseStateEstop {
public:
	bool isPseudoStartState() override {return true;};
};



#endif /* SRC_MACHINEFSM_SUBFSMESTOP_SUBPSEUDOSTARTSTATEESTOP_H_ */
