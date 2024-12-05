/*
 * Client.h
 *
 *  Created on: 08.11.2024
 *      Author: Nico, Paul
 */
#ifndef SRC_CLIENT_H_
#define SRC_CLIENT_H_

class DispatcherClient {
public:
    DispatcherClient();
    virtual ~DispatcherClient();

    struct Event {
    	int type;
    	int value;
    };
    
    void kill();

protected:

    int m_coid;
    int m_chanid;

    //virtual void handleEvents() = 0;

    Event listen();
    void sendEvent(int code, int value);
    void subscribe(int eventType);
    void unsubscribe(int eventType);

private:
    void sendSubscriptionMessage(int code, int value);
};

#endif
