/*
 * Client.h
 *
 *  Created on: 08.11.2024
 *      Author: Nico, Paul
 */
#ifndef CLIENT_H_
#define CLIENT_H_

class DispatcherClient {
public:
    DispatcherClient();
    virtual ~DispatcherClient();

    struct Event {
    	int type;
    	int value;
    };
    
protected:

    int m_coid;
    int m_chanid;

    //virtual void handleEvents() = 0;

    Event listen();
    void sendEvent(int code, int value);
    void subscribe(int event_type);
    void unsubscribe(int event_type);
    void kill();

private:
    void sendSubscriptionMessage(int code, int value);
};

#endif
