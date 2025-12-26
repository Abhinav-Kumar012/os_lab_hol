#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
static inline void exit_seq(char* restrict a){
    fprintf(stderr,"%s\n",a);
    exit(EXIT_FAILURE);
}
int main(void){
    int sd = socket(AF_INET,SOCK_STREAM,0);
    if(sd < 0){
        exit_seq("socket failed");
    }
    struct sockaddr_in server = {
        .sin_family = AF_INET,
        .sin_addr.s_addr = INADDR_ANY,
        .sin_port = htons(8080)
    },client;
    if(bind(sd,(struct sockaddr *)&server,sizeof(server)) != 0){
        exit_seq("bind failed");
    }
    if(listen(sd,10) < 0){
        exit_seq("listen failed");
    }
    int size_cli = sizeof(client);
    int csd = accept(sd,(struct sockaddr *)&client,&size_cli);
    if(csd < 0){
        exit_seq("accept failed");
    }
    char in[100] = {'\0'};
    read(csd,in,100);
    printf("message from client : %s",in);
    memset(in,'\0',100);
    printf("message to client : ");
    fflush(stdout);
    int s1 = read(STDIN_FILENO,in,100);
    write(csd,in,s1);
    close(sd);
    return 0;
}