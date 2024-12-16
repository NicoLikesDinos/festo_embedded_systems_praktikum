/*
 * ItemSequenceFesto2.cpp
 *
 *  Created on: 11.12.2024
 *      Author: ftnk1
 */

#include "ItemSequenceFesto2.h"

ItemSequenceFesto2::ItemSequenceFesto2(DispatcherClient *itemSequenceHandler, MotorContext *motorContext)
	: ItemSequenceBase(itemSequenceHandler, motorContext){
	//TODO
}

ItemSequenceFesto2::~ItemSequenceFesto2() {
	// TODO Auto-generated destructor stub
}

void ItemSequenceFesto2::processEvent(DispatcherClient::Event event){//TODO

}


void ItemSequenceFesto2::processEventInRunning(int type, int value){//TODO


}
void ItemSequenceFesto2::processEventInError(int type, int value){//TODO


}
void ItemSequenceFesto2::processEventInErrorSortingRequest(int type, int value){//TODO


}
//TODO
//TODO
//TODO
