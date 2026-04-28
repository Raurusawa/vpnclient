#include "vpnclient.h"

int main(int argc, char* argv[])
{
	if (argc <= 2) {
		printf("usage: %s server_ip port_number\n", basename(argv[0]));
		return 1;
	}
	char* ip = argv[1];
	int port = atoi(argv[2]);
	//first need to request an ip from server
	//and get local ip
	struct sockaddr_in local_IP;
	char* tun_ip = get_ip_from_server(ip, port, &local_IP);
	char buf[40];
	local_IP.sin_family = AF_INET;
	inet_ntop(AF_INET, &local_IP.sin_addr, buf, sizeof(buf));
	printf("localIP: %s\n", buf);
	local_IP.sin_port = htons(CLIENT_PORT);
	printf("get ip:%s\n", tun_ip);
	//init udp socket
	printf("init udp socket\n");
	struct sockaddr_in server = init_udp_socket(ip, port);
	int mysockfd = socket(PF_INET, SOCK_DGRAM, 0);
	if (mysockfd < 0) {
		perror("create mysockfd failed\n");
		return 1;
	}
	if (bind(mysockfd, (struct sockaddr*)&local_IP, sizeof(local_IP)) < 0) {
		printf("bind mysockfd failed, errno = %d\n\n", errno);
		return 1;
	}
	printf("mysockfd: %d\n", mysockfd);
	int server_sockfd = socket(PF_INET, SOCK_DGRAM, 0);
	if (server_sockfd < 0) {
		perror("create server_sockfd failed\n");
		close(mysockfd);
		return 1;
	}
	//then client init its tun device
	printf("init tun device\n");
	char dev_name[IFNAMSIZ] = TUN_DEV_NAME;
	int tun_fd = init_tun_dev(dev_name, tun_ip, TUN_NETMASK);
	if (tun_fd < 0) {
		perror("init_tun_dev failed\n");
		close(mysockfd);
		close(server_sockfd);
		return 1;
	}
	printf("add_route\n");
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
	printf("starting send_thread\n");
	int* pParam = (int*)&paramA;
	*((struct sockaddr_in**)pParam) = &server;
	pParam[2] = tun_fd;
	pParam[3] = server_sockfd;
	printf("tun_fd: %d, server_sockfd:%d\n", tun_fd, server_sockfd);
	pthread_t sendThread = start_thread(send_thread, &paramA);

	printf("starting recv_thread\n");
	pParam = (int*)&paramB;
	pParam[0] = tun_fd;
	pParam[1] = mysockfd;
	pthread_t recvThread = start_thread(recv_thread, &paramB);
	printf("running...\n");
	while(1) {
		sleep(1);
	}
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
