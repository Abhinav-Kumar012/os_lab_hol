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
    int id = msgget(k,IPC_CREAT | DEFAULT_MODE);
    if(id == -1){
        exit_seq("msgget failed");
    }
    int s = msgctl(id,IPC_RMID,NULL);
    if(s != 0){
        exit_seq("msgctl rmid failed");
    }
    return 0;
}