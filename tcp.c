#include "tcp.h"

struct sockaddr_in init_server_addr(const char* server_ip, const int port)
{
	struct sockaddr_in server;
	server.sin_family = AF_INET;
	inet_pton(AF_INET, server_ip, &server.sin_addr);
	server.sin_port = htons(port);
	return server;
}

int init_tcp_socket()
{
	return socket(PF_INET, SOCK_STREAM, 0);
}

char* get_ip_from_server(const char* server_ip, const int port, struct sockaddr_in* local_IP)
{
	int sockfd = init_tcp_socket();
	if (sockfd < 0) {
		perror("init_tcp_socket failed\n");
		return NULL;
	}
	struct sockaddr_in server = init_server_addr(server_ip, port);
	int ret = connect(sockfd, (struct sockaddr*)&server, sizeof(server));
	if (ret < 0) {
		perror("connection failed\n");
		close(sockfd);
		return NULL;
	}
	char buf[0x100] = REQ_MSG;
	char* IP = (char*)malloc(100);
	memset(IP, 0, sizeof(IP));
	while (!IP[0]) {
		send(sockfd, buf, sizeof(buf), 0);
		recv(sockfd, IP, 100, 0);
		printf("recv ip:%s\n", IP);
	}
	socklen_t local_len = sizeof(struct sockaddr_in);
	getsockname(sockfd, (struct sockaddr*)local_IP, &local_len);
	//get local ip
	close(sockfd);
	return IP;
}
