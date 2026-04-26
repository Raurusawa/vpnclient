#ifndef TUN_H
#define TUN_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <linux/if_tun.h>
#include <linux/ip.h>
#include <linux/icmp.h>
#include <arpa/inet.h>
#include <linux/route.h>
#include <unistd.h>
#include "def.h"

int tun_alloc(char* dev_name, const int flags);	//return the opened tun device
int configure_interface(const char* ifname, const char* ip_str, const char* mask_str);
int add_route(const char* ifname, const char* dest_str, const char* gateway_str, const char* netmask);
void print_ip_header(const unsigned char* packet, int len);
int init_tun_dev(char* in_dev_name, const char* in_tun_ip, const char* in_tun_netmask);

#endif
