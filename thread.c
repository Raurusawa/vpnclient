#include "thread.h"



void* send_thread(void* arg) //read from tun_dev and send to server
{
	ThreadParams* params = (ThreadParams*)arg;
	int* pParam = (int*)params;
	struct sockaddr_in* server = *(struct sockaddr_in**)pParam;
	int tun_fd = pParam[2];
	int sockfd = pParam[3];
	printf("thread tun_fd: %d, server_sockfd: %d\n", tun_fd, sockfd);
	char packet[MAX_UDPPACK_SIZE];
	int nread;
	while(1) {
		nread = read(tun_fd, packet, sizeof(packet));
		if (nread < 0) { //NO DATA
			if (errno == EAGAIN) {
				continue;
			}
			else {
				printf("exit errno = %d\n", errno);
				break;
			}
		}
		else {
			//ip packet send to server
			print_ip_header(packet, nread);
			struct iphdr* iph = (struct iphdr*)packet;
			if (nread >= (int)sizeof(struct iphdr) && iph->version == 4) {
				sendto(sockfd, packet, nread, 0, (struct sockaddr*)server, sizeof(*server));
				printf("sended ip packet, size:%d\n", nread);
			}
		}
	}
}

void* recv_thread(void* arg)
{
	ThreadParams* params = (ThreadParams*)arg;
	int* pParam = (int*)params;
	int tun_fd = pParam[0];
	int client_sockfd = pParam[1];
	char packet[MAX_UDPPACK_SIZE];
	int nread;
	struct sockaddr_in server;
	socklen_t server_len = sizeof(server);
	while (1) {//recieve from server
		nread = recvfrom(client_sockfd, packet, sizeof(packet), 0, (struct sockaddr*)&server, &server_len);
		printf("recieve packet\n");
		write(tun_fd, packet, nread);
	}	
}

pthread_t start_thread(thread_func_t thread_func, ThreadParams* param)
{
	pthread_t my_thread;
	int ret = pthread_create(&my_thread, NULL, thread_func, (void*)param);
	return my_thread;
}


