#ifndef RESP_INCLUDED
#define RESP_INCLUDED

#define MAX_STR		1024
#define LISTEN_PORT	54321
#define LOGFILE "server.csv"

struct Info{
	int rate;
	float temp;
	int steps;
	char stats[100];
	int rateC;
	int tempC;
	int stepsC;
	int batt;
};

struct thread_arg {
	struct Info bandInfo;
	int comm_fd;
};

void* client_handler(void *ptr){
		char str[MAX_STR];
		struct thread_arg* pargs = (struct thread_arg*)ptr;
		int comm_fd = pargs->comm_fd;
		struct Info bandInfo = pargs->bandInfo;
		while (1) { //keep reading from connected client
			memset(str, 0, MAX_STR);
			int num_bytes = read(comm_fd, str, MAX_STR-1);
			if (num_bytes == -1) {
				fprintf(stderr, "ERROR: read()\n");
				return NULL;
			}
			else if (num_bytes == 0) {
				printf("Client disconnected normally, waiting for next client...\n");
				break;
			}

			if(strcmp(str,"RESET\n")==0){
				bandInfo.rateC=0;
				bandInfo.tempC=0;
				bandInfo.stepsC=0;
				strcpy(str,"OK\n");
				FILE *fp = fopen(LOGFILE, "w");
				fputs("",fp);
				fclose(fp);
			}
			else if (strcmp(str,"TEMP\n")==0){
				bandInfo.tempC++;

				FILE *fp = fopen(LOGFILE, "a");
				char dataAppend[2048];
				str[strcspn(str,"\n")] = '\0';
				sprintf(dataAppend, "\n%s,%.1f",str,bandInfo.temp);
				fputs(dataAppend,fp);
				fclose(fp);

				sprintf(str,"%.1f\n",bandInfo.temp);
			}
			else if (strcmp(str,"STEPS\n")==0){
				bandInfo.stepsC++;

				FILE *fp = fopen(LOGFILE, "a");
				char dataAppend[2048];
				str[strcspn(str,"\n")] = '\0';
				sprintf(dataAppend, "\n%s,%d",str,bandInfo.steps);
				fputs(dataAppend,fp);
				fclose(fp);

				sprintf(str,"%d\n",bandInfo.steps);
			}
			else if (strcmp(str,"RATE\n")==0){
				bandInfo.rateC++;

				FILE *fp = fopen(LOGFILE, "a");
				char dataAppend[2048];
				str[strcspn(str,"\n")] = '\0';
				sprintf(dataAppend, "\n%s,%d",str,bandInfo.rate);
				fputs(dataAppend,fp);				
				fclose(fp);
                
                //RATE,125
				sprintf(str,"%d\n",bandInfo.rate);
			}
			else if (strcmp(str,"STATS\n")==0){
				sprintf(bandInfo.stats,"BATT:%d,RATE:%d,TEMP:%d,STEPS:%d\n",bandInfo.batt,bandInfo.rateC,bandInfo.tempC,bandInfo.stepsC);
				strcpy(str,bandInfo.stats);
			}
			else{
				strcpy(str,"UNKNOWN\n");
			}
			printf("Echoing back - %s\n",str);

			

			if (write(comm_fd, str, strlen(str)+1) < 0){
				fprintf(stderr, "ERROR: read()\n");
				return NULL;
			}
		}
		return NULL;
}
#endif