/*
 * Client.h
 *
 *  Created on: 08.11.2024
 *      Author: Nico, Paul
 */
#ifndef SRC_CLIENT_H_
#define SRC_CLIENT_H_

#include <list>

class DispatcherClient {
public:
    DispatcherClient();
    virtual ~DispatcherClient();

    struct Event {
    	int type;
    	int value;
    };


    int m_coid;
    int m_chanid;

    //virtual void handleEvents() = 0;

    Event listen();
    void sendEvent(Event event);
    void sendEvent(int code, int value);
    void subscribe(int eventType);
    void unsubscribe(int eventType);
    void unsubscribeAll();

    void kill();

private:
    std::list<uint32_t> m_subscribedEvents;

    void sendSubscriptionMessage(bool subscribe, int code, int value);
};

#endif
