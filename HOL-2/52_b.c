#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <pthread.h>
static inline void exit_seq(char* restrict a){
    fprintf(stderr,"%s\n",a);
    exit(EXIT_FAILURE);
}
void *thread_fun(void *sd){
    int csd = *(int *)sd;
    char buff[100];
    int s1 = read(csd,buff,100);
    if(s1 <= 0){
        exit_seq("read failed");
    }
    printf("message from client : %s",buff);
    char out[] = "sample message\n";
    write(csd,out,sizeof(out));
}
int main(void){
    int sd = socket(AF_INET,SOCK_STREAM,0);
    if(sd < 0){
        exit_seq("socket failed");
    }
    struct sockaddr_in server = {
        .sin_family = AF_INET,
        .sin_addr = INADDR_ANY,
        .sin_port = htons(8080)
    },client;
    if(bind(sd,(struct sockaddr *)&server,sizeof(server)) < 0){
        exit_seq("bind failed");
    }
    if(listen(sd,10) < 0){
        exit_seq("listen failed");
    }
    while(1){
        int len_cli = sizeof(client);
        int csd = accept(sd,(struct sockaddr *)&client,&len_cli);
        if(csd < 0){
            exit_seq("csd failed");
        }
        pthread_t thread;
        if(pthread_create(&thread,NULL,thread_fun,(void *)&csd) < 0){
            exit_seq("thread creation failed");
        }
        if(pthread_detach(thread) != 0){
            printf("pthread detach failed");
        }
    }
    close(sd);
    return 0;
}