#include <unistd.h>
#include <netdb.h>
#include <stdio.h>
#include <string.h>  	//strlen
#include <ctype.h>
#include <pthread.h>

#include "response.h"

int main(void) {
	int listen_fd, comm_fd;
	struct sockaddr_in servaddr;

	struct Info bandInfo;
	FILE *fp = fopen(LOGFILE, "r");
	if (fp == NULL) {
		FILE *fp = fopen(LOGFILE, "w");
		fclose(fp);
	}else{
		char logs[2048];
		char * line = NULL;
		size_t len = 0;
		ssize_t read;
		while ((read = getline(&line, &len, fp)) != -1) {
			char currLogs[MAX_STR];
			strcpy(currLogs,logs);
			sprintf(logs,"%s%s\n",currLogs,line);
		}
		printf("%s",logs);
	}

	bandInfo.rate = 125;
	bandInfo.temp = 35.5;
	bandInfo.steps = 5000;
	bandInfo.batt = 80;
	bandInfo.rateC = 0;
	bandInfo.stepsC = 0;
	bandInfo.tempC = 0;
	
	listen_fd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (listen_fd == -1) {
		fprintf(stderr, "ERROR: socket()\n");
		return -1;
	}
	int enable_reuse = 1;
	if (setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &enable_reuse, sizeof(int)) < 0) {
		fprintf(stderr, "ERROR: setsockopt(SO_REUSEADDR) failed\n");
		return -2;
	}

	memset(&servaddr, 0, sizeof(servaddr));
	servaddr.sin_family = AF_INET;
	servaddr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
	servaddr.sin_port = htons(LISTEN_PORT);

	if (bind(listen_fd, (struct sockaddr *) &servaddr, sizeof(servaddr)) == -1) {
		fprintf(stderr, "ERROR: bind()\n");
		return -3;
	}

	if (listen(listen_fd, 10) == -1) {
		fprintf(stderr, "ERROR: listen()\n");
		return -4;
	}

	while (1) { //keep accepting new clients
		comm_fd = accept(listen_fd, (struct sockaddr*) NULL, NULL);
		if (comm_fd == -1) {
			fprintf(stderr, "ERROR: accept()\n");
			return -5;
		}
		pthread_t thread;
		struct thread_arg args;
		args.bandInfo = bandInfo;
		args.comm_fd = comm_fd;
		int r1 = pthread_create(&thread, NULL, client_handler, &args);
		printf("Client %s\n", r1 == 0 ? "connected" : "failed");
	}
}
