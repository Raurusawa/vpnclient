#include "thread.h"



void* send_thread(void* arg) //read from tun_dev and send to server
{
	ThreadParams* params = (ThreadParams*)arg;
	int* pParam = (int*)params->param;
	struct sockaddr_in* server = (struct sockaddr_in*)pParam[0];
	int tun_fd = pParam[1];
	int sockfd = pParam[2];
	char packet[MAX_UDPPACK_SIZE];
	int nread;
	while(1) {
		nread = read(tun_fd, packet, sizeof(packet));
		if (nread < 0) { //NO DATA
			if (errno == EAGAIN) {
				continue;
			}
			else {
				perror("exit\n");
				break;
			}
		}
		else {
			//ip packet send to server
			struct iphdr* iph = (struct iphdr*)packet;
			if (nread >= (int)sizeof(struct iphdr) && iph->version == 4) {
				sendto(sockfd, packet, nread, 0, (struct sockaddr*)server, sizeof(server));
				printf("sended ip packet, size:%d\n", nread);
			}
		}
	}
}

void* recv_thread(void* arg)
{
	ThreadParams* params = (ThreadParams*)arg;
	int* pParam = (int*)params->param;
	int tun_fd = pParam[0];
	int server_sockfd = pParam[1];
	char packet[MAX_UDPPACK_SIZE];
	int nread;
	struct sockaddr_in client;
	socklen_t client_len = sizeof(client);
	while (1) {
		nread = recvfrom(server_sockfd, packet, sizeof(packet), 0, (struct sockaddr*)&client, &client_len);
		write(tun_fd, packet, nread);
	}	
}

pthread_t start_thread(thread_func_t thread_func, ThreadParams* param)
{
	pthread_t my_thread;
	int ret = pthread_create(&my_thread, NULL, thread_func, (void*)param);
	return my_thread;
}


