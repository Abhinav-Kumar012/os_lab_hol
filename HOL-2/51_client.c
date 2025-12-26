#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
static inline void exit_seq(char* restrict a){
    fprintf(stderr,"%s\n",a);
    exit(EXIT_FAILURE);
}
int main(){
    int sd = socket(AF_INET,SOCK_STREAM,0);
    if(sd < 0){
        exit_seq("socket failed");
    }
    struct sockaddr_in server = {
        .sin_family = AF_INET,
        .sin_addr.s_addr = inet_addr("127.0.0.1"),
        .sin_port = htons(8080)
    };
    if(connect(sd,(struct sockaddr *)&server,sizeof(server)) == -1){
        exit_seq("connect failed");
    }
    char in[100] = {'\0'};
    printf("message to server : ");
    fflush(stdout);
    int s1 = read(STDIN_FILENO,in,100);
    write(sd,in,s1);
    memset(in,'\0',100);
    read(sd,in,100);
    printf("message from server : %s",in);
    close(sd);
    return 0;
}
