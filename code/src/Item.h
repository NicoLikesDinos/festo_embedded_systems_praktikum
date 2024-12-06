/*
 * Item.h
 *
 *  Created on: 05.12.2024
 *      Author: Nico
 */

#ifndef SRC_ITEM_H_
#define SRC_ITEM_H_

#include "ContextClient.h"

class Item : public ContextClient {
    public:
        Item();
        virtual ~Item();

        int32_t m_pieceID;
        int8_t m_pieceType;
        void evalState();
};


#endif /* SRC_ITEM_H_ */
