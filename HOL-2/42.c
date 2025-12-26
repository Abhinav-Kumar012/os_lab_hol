#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/msg.h>
#include <sys/ipc.h>
#include <time.h>
#define DEFAULT_MODE 0644
static inline void exit_seq(char* restrict a){
    fprintf(stderr,"%s\n",a);
    exit(EXIT_FAILURE);
}
static inline void pretty_print(struct msqid_ds * restrict ptr_info){
    struct ipc_perm perms = ptr_info->msg_perm;
    printf("permissions : %d\n",perms.mode);
    printf("uid : %d\ngid : %d\n",perms.uid,perms.gid);
    printf("time of last message sent : %s",ctime(&ptr_info->msg_stime));
    printf("time of last message received : %s",ctime(&ptr_info->msg_rtime));
    printf("time of last change in message queue : %s",ctime(&ptr_info->msg_ctime));
    printf("size of queue : %ld\n",ptr_info->__msg_cbytes);
    printf("number of message in the queue : %ld\n",ptr_info->msg_qnum);
    printf("max number of bytes allowed : %ld\n",ptr_info->msg_qbytes);
    printf("pid of msgsnd : %d\npid of msgrcv : %d\n",ptr_info->msg_lspid,ptr_info->msg_lrpid);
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
    struct msqid_ds info;
    int s = msgctl(id,IPC_STAT,&info);
    if(s != 0){
        exit_seq("msgctl failed");
    }
    pretty_print(&info);
    return 0;
}