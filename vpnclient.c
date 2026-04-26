#include "vpnclient.h"

int main(int argc, char* argv[])
{
	if (argc <= 2) {
		printf("usage: %s server_ip port_number\n", basename(argv[0]));
		return 1;
	}
	char* ip = argv[1];
	int port = atoi(argv[2]);
	//init udp socket
	struct sockaddr_in server = init_udp_socket(ip, port);
	int mysockfd = socket(PF_INET, SOCK_DGRAM, 0);
	if (mysockfd < 0) {
		perror("create mysockfd failed\n");
		return 1;
	}
	if (bind(mysockfd, (struct sockaddr*)&server, sizeof(server)) < 0) {
		printf("bind mysockfd failed, errno = %d\n\n", errno);
		return 1;
	}
	int server_sockfd = socket(PF_INET, SOCK_DGRAM, 0);
	if (server_sockfd < 0) {
		perror("create server_sockfd failed\n");
		close(mysockfd);
		return 1;
	}
	//first need to request an ip from server
	char* tun_ip = get_ip_from_server(ip, port);	
	//then client init its tun device
	int tun_fd = init_tun_dev(TUN_DEV_NAME, tun_ip, TUN_NETMASK);
	if (tun_fd < 0) {
		perror("init_tun_dev failed\n");
		close(mysockfd);
		close(server_sockfd);
		return 1;
	}
	int ret = add_route(TUN_DEV_NAME, SUBNET_ADDR, tun_ip, TUN_NETMASK);
	if (ret < 0) {
		perror("add_route failed\n");
		close(mysockfd);
		close(tun_fd);
		close(server_sockfd);
		return 1;
	}
	unsigned char packet[MAX_UDPPACK_SIZE];
	
	//init part upon
	ThreadParams paramA;
	ThreadParams paramB;
	int* pParam = (int*)paramA.param;
	pParam[0] = (int)&server;
	pParam[1] = tun_fd;
	pParam[2] = mysockfd;
	pthread_t sendThread = start_thread(send_thread, &paramA);

	pParam = (int*)paramB.param;
	pParam[0] = tun_fd;
	pParam[1] = server_sockfd;
	pthread_t recvThread = start_thread(recv_thread, &paramB);
	
		/*
	while (1) {
		int nread = read(tun_fd, packet, sizeof(packet));
		if (nread < 0){ //no data
			if (errno == EAGAIN) {
				continue;
			}
			else {
				perror("read from TUN\n");
				break;
			}
		}
		else {
			//ip packet to send to server
			print_ip_header(packet, nread);
			struct iphdr* iph = (struct iphdr*)packet;
			if (nread >= (int)sizeof(struct iphdr) && iph->version == 4) {
				sendto(mysockfd, packet, nread, 0, (struct sockaddr*)&server, sizeof(server));
			}
		}

	}
*/
	close(tun_fd);
	return 0;
}
