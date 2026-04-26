#ifndef UDP_H
#define UDP_H

#include <stdio.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdlib.h>

#include "def.h"

struct sockaddr_in init_udp_socket(const char* server_ip, const int server_port);


#endif
