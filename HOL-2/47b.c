#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#define DEFAULT_MODE 0644
static inline void exit_seq(char* restrict a){
    fprintf(stderr,"%s\n",a);
    exit(EXIT_FAILURE);
}
int main(void){
    key_t key = ftok(".",'A');
    if(key == -1){
        exit_seq("ftok failed");
    }
    int id = shmget(key,100,IPC_CREAT | DEFAULT_MODE);
    if(id == -1){
        exit_seq("shmget failed");
    }
    char *data = (char*)shmat(id,NULL,SHM_RDONLY);
    printf("enter data : ");
    fflush(stdout);
    int size = read(STDIN_FILENO,data,99);
    if(size <= 0){
        exit_seq("read failed");
    }
    printf("done\n");
    return 0;
}