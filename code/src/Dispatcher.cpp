/*
 * Dispatcher.cpp
 *
 *  Created on: 08.11.2024
 *      Author: Nico, Paul
 */

#include <iostream>
#include <vector>
#include <cstring>
#include <cstdlib>
#include <sys/neutrino.h>
#include <sys/dispatch.h>

#define MAX_CLIENTS 10

struct Client {
    int event_type;
    int client_coid;
};

class Dispatcher {
public:
    Dispatcher() {
        attach = name_attach(NULL, "event_dispatcher", 0);
        if (attach == NULL) {
            perror("name_attach");
            exit(EXIT_FAILURE);
        }
        std::cout << "Event-Dispatcher gestartet..." << std::endl;
    }

    ~Dispatcher() {
        name_detach(attach, 0);
    }

    void run() {
        char message[256];
        int rcvid;

        while (true) {
            rcvid = MsgReceive(attach->chid, &message, sizeof(message), NULL);
            if (rcvid == -1) {
                perror("MsgReceive");
                continue;
            }

            if (strncmp(message, "register", 8) == 0) {
                int event_type = std::atoi(&message[9]);
                registerClient(rcvid, event_type);
            } else if (strncmp(message, "event", 5) == 0) {
                int event_type = std::atoi(&message[6]);
                dispatchEvent(event_type, message);
            }

            MsgReply(rcvid, EOK, NULL, 0);
        }
    }

private:
    name_attach_t *attach;
    std::vector<Client> clients;

    void registerClient(int coid, int event_type) {
        if (clients.size() < MAX_CLIENTS) {
            clients.push_back({event_type, coid});
            std::cout << "Client " << coid << " für Event-Typ " << event_type << " registriert." << std::endl;
        } else {
            std::cout << "Maximale Anzahl von Clients erreicht." << std::endl;
        }
    }

    void dispatchEvent(int event_type, const char* message) {
        for (const auto& client : clients) {
            if (client.event_type == event_type) {
                MsgSend(client.client_coid, message, std::strlen(message) + 1, NULL, 0);
            }
        }
    }
};
