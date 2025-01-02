/*
 * InitCalibration.cpp
 *
 *  Created on: 13.12.2024
 *      Author: pfks9
 */

#include "InitCalibration.h"
#include "IdleCalibration.h"

	void InitCalibration::enterByDefaultEntryPoint(){
	entry();
	subStateMachineCalibration->enterViaPseudoStart();
	}

	void InitCalibration::leavingState(){
	subStateMachineCalibration->leavingState();
	exit();
	}

	void InitCalibration::handleDefaultExit(const TriggerProcessingState &processingstate) {
		if (processingstate == TriggerProcessingState::endstatereached) {
			// leavingState();         // not needed, as sub-state machine cannot act anymore.
			LOG("[InitCalibration] endstatereached")
			subStateMachineCalibration->exit();   // just call own exit.
			new(this) IdleCalibration;
			enterByDefaultEntryPoint();
		}
	}

	void InitCalibration::entry(){

	}

	void InitCalibration::exit(){

	}

    void InitCalibration::lightBarrier1(uint32_t val){
    	TriggerProcessingState processingstate = subStateMachineCalibration->lightBarrier1(val);
    	handleDefaultExit(processingstate);
	}

    void InitCalibration::heightSensorSample(uint32_t val){
    	TriggerProcessingState processingstate = subStateMachineCalibration->heightSensorSample(val);
    	handleDefaultExit(processingstate);
	}

    void InitCalibration::lightBarrier2(uint32_t val){
    	TriggerProcessingState processingstate = subStateMachineCalibration->lightBarrier2(val);
    	handleDefaultExit(processingstate);
	}

    void InitCalibration::metal(uint32_t val){
    	TriggerProcessingState processingstate = subStateMachineCalibration->metal(val);
    	handleDefaultExit(processingstate);
	}

    void InitCalibration::sortingAnswer(uint32_t val){
    	TriggerProcessingState processingstate = subStateMachineCalibration->sortingAnswer(val);
    	handleDefaultExit(processingstate);
	}

    void InitCalibration::lightBarrier3(uint32_t val){
    	TriggerProcessingState processingstate = subStateMachineCalibration->lightBarrier3(val);
    	handleDefaultExit(processingstate);
	}

    void InitCalibration::lightBarrier4(uint32_t val){
    	TriggerProcessingState processingstate = subStateMachineCalibration->lightBarrier4(val);
    	handleDefaultExit(processingstate);
	}

    void InitCalibration::extLightBarrier3(uint32_t val){
    	TriggerProcessingState processingstate = subStateMachineCalibration->extLightBarrier3(val);
    	handleDefaultExit(processingstate);
	}

    void InitCalibration::extLightBarrier1(uint32_t val){
    	TriggerProcessingState processingstate = subStateMachineCalibration->extLightBarrier1(val);
    	handleDefaultExit(processingstate);
	}

    void InitCalibration::startShort(uint32_t val){
    	TriggerProcessingState processingstate = subStateMachineCalibration->startShort(val);
    	handleDefaultExit(processingstate);
	}

    void InitCalibration::timerEvent(uint32_t val){
    	TriggerProcessingState processingstate = subStateMachineCalibration->timerEvent(val);
    	handleDefaultExit(processingstate);
	}

    void InitCalibration::syncEvent(uint32_t val){
		TriggerProcessingState processingstate = subStateMachineCalibration->syncEvent(val);
		handleDefaultExit(processingstate);
	}


    void InitCalibration::intEstop(uint32_t val){
	subStateMachineCalibration->leavingState();
	exit();
	new(this)IdleCalibration;
	enterByDefaultEntryPoint();
	}

    void InitCalibration::extEstop(uint32_t val){
	subStateMachineCalibration->leavingState();
	exit();
	new(this)IdleCalibration;
	enterByDefaultEntryPoint();
	}

    void InitCalibration::connectionLost(uint32_t val){
	subStateMachineCalibration->leavingState();
	exit();
	new(this)IdleCalibration;
	enterByDefaultEntryPoint();
	}
