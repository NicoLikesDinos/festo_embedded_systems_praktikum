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
	//ghost item id -> -1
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
//newitem //message to set initial item values
//TODO
//TODO
//no new item ID
//item already exists when recieving
//item init message after recieving info from passitemfsm
//in case of warning when answering sorting request consider everything


//end belt msg: send(ext_update_end, Itemtypesforsortingseq::type)


//wenn binär falsch error
