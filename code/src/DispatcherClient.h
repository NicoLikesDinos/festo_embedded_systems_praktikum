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

protected:

    int m_coid;
    int m_chanid;

    //virtual void handleEvents() = 0;

    Event listen();
    void sendEvent(Event event);
    void sendEvent(int code, int value);
    void subscribe(int eventType);
    void unsubscribe(int eventType);

    void kill();

private:
    void sendSubscriptionMessage(bool subscribe, int code, int value);
};

#endif
