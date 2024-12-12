/*
 * Dispatcher.h
 *
 *  Created on: 08.11.2024
 *      Author: Nico, Paul
 */

#ifndef SRC_DISPATCHER_H_
#define SRC_DISPATCHER_H_

#include <vector>
#include <sys/neutrino.h>
#include <sys/dispatch.h>
#include <thread>

#define DISPATCHER_NAME "dispatcher"
#define DISPATCHER_EXTERNAL_EVENTS_NAME "dispatcher_ext"
#define DISPATCHER_SUBSCRIBE "dispatcher_subscribe"
#define DISPATCHER_UNSUBSCRIBE "dispatcher_unsubscribe"

class Dispatcher {
public:
    Dispatcher();
    ~Dispatcher();

private:
    struct ClientData {
        int event_type;
        int client_coid;
        int client_id;
    };

    name_attach_t *m_dispatchChannel;
    name_attach_t *m_extDispatchChannel;
    name_attach_t *m_extDispatchChannelIn;
    name_attach_t *m_subscribeChannel;
    name_attach_t *m_unsubscribeChannel;
    int m_externalCoId;
    std::vector<ClientData> m_clients;
    std::thread m_dispatchThread;
    std::thread m_extDispatchThread;
    std::thread m_extReceivingThread;
    std::thread m_subscriptionThread;
    std::thread m_unsubscriptionThread;

    // internal method to subscribe
    void registerClient(int coid, int choid, int eventType);
    // internal method to unsubscribe
    void unregisterClient(int coid, int eventType);
    // internal method to dispatch a event to subscribers
    void dispatchEvent(int event_type, int value);
    void dispatchExtEvent(int eventType, int value);
    // the dispatch thread will run here
    void dispatchRoutine();
    void extDispatchRoutine();
    void extReceivingRoutine();
    // the subscription thread will run here
    void subscriptionRoutine();
    void unsubscriptionRoutine();
};

#endif // SRC_DISPATCHER_H_
