#ifndef TCP_H
#define TCP_H

#include "def.h"
#include <netinet/in.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>

struct sockaddr_in init_server_addr(char* server_ip, int port);
int init_tcp_socket();
char* get_ip_from_server(char* server_ip, int port);

#endif
