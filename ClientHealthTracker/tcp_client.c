#include <arpa/inet.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STR		1024
#define LISTEN_PORT	54321

#define DEFAULTFILE "defaultClient.csv"

int main(int argc, char *argv[]) {
	#ifdef FULL
		char filename[50];
		if(argc>1){
			sprintf(filename,"%s%s",argv[1],".csv");
		}
		else{
			strcpy(filename,DEFAULTFILE);
			printf("Default filename is used because it was not provided in the command line\n");
		}
		FILE *fp = fopen(filename, "r");
		if (fp == NULL) {
			FILE *fp = fopen(filename, "w");
			fclose(fp);
		}
	#endif	
	char sendline[MAX_STR], recvline[MAX_STR];
	struct sockaddr_in servaddr;
	int sockfd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (sockfd == -1) {
		fprintf(stderr, "socket() failed\n");
		return 1;
	}

	memset(&servaddr, 0, sizeof(servaddr));
	servaddr.sin_family = AF_INET;
	servaddr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
	servaddr.sin_port = htons(LISTEN_PORT);

	if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
		fprintf(stderr, "connect() failed\n");
		return 2;
	}

	while (1) {
		memset(sendline, 0, MAX_STR);
		memset(recvline, 0, MAX_STR);
		printf("Enter your request: ");
		fgets(sendline, MAX_STR-1, stdin);
		if (write(sockfd, sendline, strlen(sendline)+1) < 0) {
			fprintf(stderr, "write() failed\n");
			return 3;
		}

		if (read(sockfd, recvline, MAX_STR-1) < 0) {
			fprintf(stderr, "read() failed\n");
			return 4;
		}
		
		printf("Received: %s\n", recvline);
		#ifdef FULL
			char filename[50];
			if(argc>1){
				sprintf(filename,"%s%s",argv[1],".csv");
			}
			else{
				strcpy(filename,DEFAULTFILE);
			}

			FILE *fp = fopen(filename, "a");
			char lineAppend[2048];
			char buf[80];
			time_t now;
			struct tm  ts;
			time(&now);
			ts = *localtime(&now);
			strftime(buf, sizeof(buf), "%a %Y-%m-%d %H:%M:%S", &ts);
			
			//Tue 2022-01-04 20:17:18,35.5
			sprintf(lineAppend,"%s,%s",buf,recvline);
			fputs(lineAppend, fp);
			fclose(fp);
		#endif

		char message[250];
		if(strcmp(sendline,"TEMP\n")==0){
			int temp = atof(recvline);
			if(temp>37.8){
				strcpy(message,"FEVER");
			}else if((temp>=37)&&(temp<=37.8)){
				strcpy(message,"NORMAL");
			}else{
				strcpy(message,"LOW");
			}
		}else if(strcmp(sendline,"STEPS\n")==0){
			int steps = atoi(recvline);
			if(steps>7999){
				sprintf(message,"User has walked %d steps today", steps);
			}else if((steps>=7999)&&(steps<=2000)){
				sprintf(message,"User has walked %d steps today. A little bit more to go!", steps);
			}else{
				sprintf(message,"User has only walked %d steps today", steps);
			}		
		}else if(strcmp(sendline,"RATE\n")==0){
			int rate = atoi(recvline);
			if(rate>80){
				strcpy(message,"HIGH");
			}else if((rate>=79)&&(rate<=60)){
				strcpy(message,"NORMAL");
			}else{
				strcpy(message,"LOW");
			}		
		}else if(strcmp(sendline,"RESET\n")==0){
			strcpy(message,recvline);
		}else if(strcmp(sendline,"STATS\n")==0){
			int battery,rateC,tempC,stepsC;
			sscanf(recvline,"BATT:%d,RATE:%d,TEMP:%d,STEPS:%d",&battery,&rateC,&tempC,&stepsC);
			sprintf(message, "Battery level is %d%% and number of calls recorded for each command since last boot/reset are %d, %d, %d respectively",battery,rateC,tempC,stepsC);
		}else{
			strcpy(message,recvline);
		}

		printf("%s\n",message);
	
	}

	close(sockfd);
return 0;
}
