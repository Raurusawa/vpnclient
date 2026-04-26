#include "udp.h"

struct sockaddr_in init_udp_socket(const char* server_ip, const int server_port)
{
	//printf("connecting to server:%s port:%s\n", argv[1], argv[2]);
	//int port = atoi(server_port);
	struct sockaddr_in server;
	server.sin_family = AF_INET;
	inet_pton(AF_INET, server_ip, &server.sin_addr);
	server.sin_port = htons(server_port);
	return server;
}

