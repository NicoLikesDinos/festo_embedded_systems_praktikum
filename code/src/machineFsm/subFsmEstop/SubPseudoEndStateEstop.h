/*
 * SubPseudoEndStateEstop.h
 *
 *  Created on: 06.12.2024
 *      Author: pfks9
 */

#ifndef SRC_MACHINEFSM_SUBFSMESTOP_SUBPSEUDOENDSTATEESTOP_H_
#define SRC_MACHINEFSM_SUBFSMESTOP_SUBPSEUDOENDSTATEESTOP_H_


class SubPseudoEndStateEstop: public SubBaseStateEstop {
public:
	bool isPseudoStartState() override {return true;};
};


#endif /* SRC_MACHINEFSM_SUBFSMESTOP_SUBPSEUDOENDSTATEESTOP_H_ */
