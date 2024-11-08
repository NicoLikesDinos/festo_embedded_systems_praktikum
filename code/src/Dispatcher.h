/*
 * Dispatcher.h
 *
 *  Created on: 08.11.2024
 *      Author: Nico, Paul
 */

#include <vector>
#include <sys/neutrino.h>
#include <sys/dispatch.h>

#define DISPATCHER_NAME "dispatcher"
#define DISPATCHER_UNREGISTER_MESSAGE -1
#define REGISTER_MASK (1 << 6)


class Dispatcher {
public:
    Dispatcher();
    ~Dispatcher();
    void run();

private:
    name_attach_t *m_attach;
    std::vector<Client> m_clients;
    void registerClient(int coid, int choid, int event_type);
    void unregisterClient(int scoid, int event_type)
    void dispatchEvent(int event_type, int code);
};
