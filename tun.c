#include "tun.h"

int tun_alloc(char* dev_name, const int flags)	//return the opened tun device
{
	struct ifreq ifr;
	int fd, err;
	//printf("open\n");
	if ((fd = open("/dev/net/tun", O_RDWR)) < 0) {
		return -1;
	}
	//printf("memset\n");
	memset(&ifr, 0, sizeof(ifr));
	if (dev_name && *dev_name) { //check device name
		//printf("strncpy\n");
		strncpy(ifr.ifr_name, dev_name, IFNAMSIZ - 1);
	}
	//printf("ioctl\n");
	ifr.ifr_flags = flags;		//IFF_TUN | IFF_NO_PI
	err = ioctl(fd, TUNSETIFF, (void*)&ifr);
	if (err < 0) {
		close(fd);
		return -1;
	}
	//printf("strcpy %s %s\n", dev_name, ifr.ifr_name);
	strncpy(dev_name, ifr.ifr_name, IFNAMSIZ);
	//printf("return\n");
	return fd;
}

int configure_interface(const char* ifname, const char* ip_str, const char* mask_str)
{
	printf("configure_interface running...\n");
	printf("ifname:%s ip_str:%s mask_str:%s\n", ifname, ip_str, mask_str);
	int sockfd;
	struct ifreq ifr;
	struct sockaddr_in* sin = (struct sockaddr_in*)&ifr.ifr_addr;
	sockfd = socket(PF_INET, SOCK_DGRAM, 0);
	if (sockfd < 0) {
		return -1;
	}
	memset(&ifr, 0, sizeof(ifr));
	strncpy(ifr.ifr_name, ifname, IFNAMSIZ - 1);
	sin->sin_family = AF_INET;
	inet_pton(AF_INET, ip_str, &sin->sin_addr);
	if (ioctl(sockfd, SIOCSIFADDR, &ifr) < 0) {
		close(sockfd);
		return -1;
	}
	inet_pton(AF_INET, mask_str, &sin->sin_addr);
	if (ioctl(sockfd, SIOCSIFNETMASK, &ifr) < 0) {
		close(sockfd);
		return -1;
	}
	memset(&ifr.ifr_flags, 0, sizeof(ifr.ifr_flags));
	if (ioctl(sockfd, SIOCGIFFLAGS, &ifr) < 0) {
		close(sockfd);
		return -1;
	}
	ifr.ifr_flags |= (IFF_UP | IFF_RUNNING);
	if (ioctl(sockfd, SIOCSIFFLAGS, &ifr) < 0) {
		close(sockfd);
		return -1;
	}
	memset(&ifr.ifr_mtu, 0, sizeof(ifr.ifr_mtu));
	ifr.ifr_mtu = 1400;
	if (ioctl(sockfd, SIOCSIFMTU, &ifr) < 0) {
		close(sockfd);
		return -1;
	}
	close(sockfd);
	return 0;
}

int add_route(const char* ifname, const char* dest_str, const char* gateway_str, const char* netmask)
{
	int sockfd;
	struct rtentry route;
	struct sockaddr_in* sin;
	sockfd = socket(PF_INET, SOCK_DGRAM, 0);
	if (sockfd < 0) {
		return -1;
	}
	memset(&route, 0, sizeof(route));
	
	sin = (struct sockaddr_in*)&route.rt_dst;
	sin->sin_family = AF_INET;
	inet_pton(AF_INET, dest_str, &sin->sin_addr);
	//set dest ip
	sin = (struct sockaddr_in*)&route.rt_gateway;
	sin->sin_family = AF_INET;
	inet_pton(AF_INET, gateway_str, &sin->sin_addr);
	//set gateway ip
	sin = (struct sockaddr_in*)&route.rt_genmask;
	sin->sin_family = AF_INET;
	inet_pton(AF_INET, netmask, &sin->sin_addr);
	//set genmask

	route.rt_flags = RTF_UP | RTF_HOST | RTF_GATEWAY;
	route.rt_dev = (char*)ifname;

	if (ioctl(sockfd, SIOCADDRT, &route) < 0) {
		close(sockfd);
		return -1;
	}
	//set route
	close(sockfd);
	return 0;
}

void print_ip_header(const unsigned char* packet, int len)
{
	struct iphdr* iph = (struct iphdr*)packet;
	char src[INET_ADDRSTRLEN], dst[INET_ADDRSTRLEN];
	if (len >= (int)sizeof(struct iphdr) && iph->version == 4) {
		inet_ntop(AF_INET, &iph->saddr, src, sizeof(src));
		inet_ntop(AF_INET, &iph->daddr, dst, sizeof(dst));
		printf("IPv4: %s -> %s, proto=%d, len=%d\n", src, dst, iph->protocol, ntohs(iph->tot_len));
	}
	else {
		printf("Non-IPv4 packet or too short\n");
	}
}

int init_tun_dev(char* in_dev_name, const char* in_tun_ip, const char* in_tun_netmask)
{
	printf("init_tun_dev function running...\n");
	int tun_fd;
	tun_fd = tun_alloc(in_dev_name, IFF_TUN | IFF_NO_PI);
	if (tun_fd < 0) {
		die("tun_alloc failed\n");
	}
	printf("TUN device %s created, fd=%d\n", in_dev_name, tun_fd);
	if (configure_interface(in_dev_name, in_tun_ip, in_tun_netmask) < 0) {
		die("configure_interface failed\n");
	}
	printf("Interface %s configured with IP %s/%s and UP\n", in_dev_name, in_tun_ip, in_tun_netmask);
	return tun_fd;
	/*
	if (add_route(in_dev_name, "8.8.8.8", in_tun_ip) == 0) {
		printf("Route added: 8.8.8.8 -> dev %s\n", in_dev_name);
	}
	else {
		perror("add_route failed\n");
	}

	printf("Starting to read from TUN device...\n");
	printf("Try: ping 8.8.8.8 -I %s\n", in_dev_name);
	*/
}

