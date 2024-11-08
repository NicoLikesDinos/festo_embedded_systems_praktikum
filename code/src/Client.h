/*
 * Client.h
 *
 *  Created on: 08.11.2024
 *      Author: Nico, Paul
 */

#include <iostream>
#include <string>
#include <cstring>
#include <sys/neutrino.h>
#include <sys/dispatch.h>

class EventClient {
public:
    EventClient(int event_type) : event_type(event_type) {
        server_coid = name_open("event_dispatcher", 0);
        if (server_coid == -1) {
            perror("name_open");
            exit(EXIT_FAILURE);
        }

        registerClient();
    }

    ~EventClient() {
        name_close(server_coid);
    }

    void listen() {
        char receive_message[256];
        std::cout << "Client für Event-Typ " << event_type << " registriert. Warten auf Events..." << std::endl;

        while (true) {
            if (MsgReceive(server_coid, &receive_message, sizeof(receive_message), NULL) == -1) {
                perror("MsgReceive");
                break;
            }
            std::cout << "Empfangenes Event: " << receive_message << std::endl;
        }
    }

private:
    int server_coid;
    int event_type;

    void registerClient() {
        std::string register_message = "register " + std::to_string(event_type);

        if (MsgSend(server_coid, register_message.c_str(), register_message.size() + 1, NULL, 0) == -1) {
            perror("MsgSend");
            exit(EXIT_FAILURE);
        }
    }
};