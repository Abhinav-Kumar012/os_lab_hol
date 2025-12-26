#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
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
    struct my_msg_buf msg_rcv;
    int inp_flag = -1,flag = -1;
    printf("choose the flag for rcv [0(wait)/1(IPC_NOWAIT)] : ");
    scanf("%d",&inp_flag);
    switch (inp_flag){
        case 0:
            flag = 0;
            break;
        case 1: 
            flag = IPC_NOWAIT;
            break;
        default:
            exit_seq("please choose from 0 or 1");
            break;
    }
    int size = msgrcv(id,&msg_rcv,100*sizeof(char),1,flag);
    if(size <= 0){
        exit_seq("msgrcv failed");
    }
    printf("message received : %s",msg_rcv.mtext);
    return 0;
}