/*
 * Client.h
 *
 *  Created on: 08.11.2024
 *      Author: Nico, Paul
 */

class Client {
public:
    Client(int event_type);
    ~Client();
protected:
    int m_coid;
    int m_chanid;

    void listen();
    void sendMessageToDispatcher(int code, int value);
    void subscribe(int event_type);
    void unsubscribe(int event_type);
};