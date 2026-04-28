#ifndef DEF_H
#define DEF_H

#include <stdio.h>

#define TUN_DEV_NAME "mytun"
#define SUBNET_ADDR "176.19.1.0"
#define TUN_NETMASK "255.255.255.0"
#define MAX_UDPPACK_SIZE 1472
#define REQ_MSG "request ip"
#define CLIENT_PORT 12345

#define die(msg) do {perror(msg); exit(EXIT_FAILURE);} while (0)

#endif
