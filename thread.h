#ifndef THREAD_H
#define THREAD_H

#include "def.h"
#include "tun.h"
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <errno.h>
#include <netinet/ip.h>

typedef void* (*thread_func_t)(void*);

typedef struct {
	int thread_id;
	char param[128];
} ThreadParams;

void* send_thread(void* arg);
void* recv_thread(void* arg);
pthread_t start_thread(thread_func_t thread_func, ThreadParams* param);
#endif
