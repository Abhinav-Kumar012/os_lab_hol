#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/msg.h>
#include <sys/ipc.h>
#define DEFAULT_MODE 0644
static inline void exit_seq(char* restrict a){
    fprintf(stderr,"%s\n",a);
    exit(EXIT_FAILURE);
}
int main(void){
     key_t k = ftok("msg_file",'A');
    if(k == -1){
        exit_seq("ftok failed");
    }
    int id = msgget(k,IPC_CREAT);
    if(id == -1){
        exit_seq("msgget failed");
    }
    struct msqid_ds info;
    int s = msgctl(id,IPC_STAT,&info);
    if(s != 0){
        exit_seq("msgctl stat failed");
    }
    info.msg_perm.mode = 0700;
    if(msgctl(id,IPC_SET,&info) != 0){
        exit_seq("msgctl set failed");
    }
    return 0;
}