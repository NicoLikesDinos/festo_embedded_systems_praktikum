/*
 * Client.h
 *
 *  Created on: 08.11.2024
 *      Author: Nico, Paul
 */

class Client {
public:
    Client();
    ~Client();
protected:
    int m_coid;
    int m_chanid;

    void listen();
    void sendEvent(int code, int value);
    void sendSubscriptionMessage(int code, int value);
    void subscribe(int event_type);
    void unsubscribe(int event_type);
};
