#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main(int argc, char *argv[]){
		if(argc < 2){
			fprintf(stderr, "use like-> %s <target_ip>\n", argv[0]);
				return EXIT_FAILURE;
			    } else {
				printf("this tool is scanning ip: %s \n \nPORTS\tstate\n", argv[1]);
				   }

struct timeval timeout;
timeout.tv_sec = 0;
timeout.tv_usec = 250000;

                                                struct sockaddr_in tar;
                                                        tar.sin_family = AF_INET;
                                                        tar.sin_addr.s_addr = inet_addr(argv[1]);
				int startloop;
				int endloop = 1024;
				for(startloop =1; startloop <= endloop; startloop++){
                                                        int mys = socket(AF_INET, SOCK_STREAM, 0);
							setsockopt(mys, SOL_SOCKET, SO_SNDTIMEO, (char *)&timeout, sizeof(timeout));

							tar.sin_port = htons(startloop);

                                   printf("\033[s\033[999;1H\033[Kprograss: [%d/%d] (%d%%)\033[u", startloop, endloop, (startloop * 100) / endloop);
                                   fflush(stdout);

						int result = connect(mys, (struct sockaddr *)&tar, sizeof(tar));
						if(result == 0){
							printf("\033[u\033[K-> %d\topen\n", startloop);
							       }

						close(mys);
							    }
		 printf("\nscannong is finished now!");
	return 0;
			       }
