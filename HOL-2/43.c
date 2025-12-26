#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/msg.h>
#include <sys/ipc.h>
#define DEFAULT_MODE 0644
struct my_msg_buf {
    long mtype;
    char mtext[100];
};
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
    struct my_msg_buf msg_snd;
    msg_snd.mtype = 1;
    printf("message to send : ");
    fflush(stdout);
    int size = read(STDIN_FILENO,msg_snd.mtext,99*sizeof(char));
    if(size <= 0){
        exit_seq("read failed");
    }
    if(msgsnd(id,&msg_snd,size + 1,IPC_NOWAIT) != 0){
        exit_seq("msgsnd failed");
    }
    return 0;
}