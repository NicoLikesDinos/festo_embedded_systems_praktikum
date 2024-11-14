/*
 * Client.h
 *
 *  Created on: 08.11.2024
 *      Author: Nico, Paul
 */
#ifndef CLIENT_H_
#define CLIENT_H_

class Client {
public:
    Client();
    virtual ~Client();
protected:
    struct Event {
    	int type;
    	int value;
    };

    int m_coid;
    int m_chanid;

    virtual void handleEvents() = 0;

    Event listen();
    void sendEvent(int code, int value);
    void subscribe(int event_type);
    void unsubscribe(int event_type);

private:
    void sendSubscriptionMessage(int code, int value);
};

#endif
