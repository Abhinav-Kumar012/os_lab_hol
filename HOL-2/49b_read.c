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
    key_t key_2 = ftok(".",'p');
    int shm_id = shmget(key_2,100,DEFAULT_MODE);
    char *ptr = shmat(shm_id,NULL,0);
    if((char *)-1 == ptr){
        exit_seq("shmat failed");
    }
    printf("string id dhared memory : %s\n",ptr);
    shmdt(ptr);
    return 0;
}