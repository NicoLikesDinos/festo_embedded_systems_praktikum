/*
 * Dispatcher.h
 *
 *  Created on: 08.11.2024
 *      Author: Nico, Paul
 */

#include <vector>
#include <sys/neutrino.h>
#include <sys/dispatch.h>
#include <thread>

#define DISPATCHER_NAME "dispatcher"
#define DISPATCHER_SUBSCRIBE "dispatcher_subscribe"
#define SUBSCRIBE_MASK (1 << 6)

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
    name_attach_t *m_subscribeChannel;
    std::vector<ClientData> m_clients;
    std::thread m_dispatchThread;
    std::thread m_subscriptionThread;
    void registerClient(int coid, int choid, int event_type);
    void unregisterClient(int scoid, int event_type);
    void dispatchEvent(int event_type, int value);
    void dispatchRoutine();
    void subscriptionRoutine();
};
