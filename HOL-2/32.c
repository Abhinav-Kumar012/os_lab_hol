#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
static inline void exit_seq(char *a){
    fprintf(stderr,"%s\n",a);
    exit(1);
}
int main(void){
    int fd[2];
    int s1 = pipe(fd);
    if(s1 != 0){
        exit_seq("pipe creation failed");
    }
    int x = fork();
    if(x != 0){
        close(fd[0]);
        char buff[100] = {'\0'};
        printf("string to send from parent pid %d : ",getpid());
        scanf("%s",buff);
        ssize_t p = write(fd[1],buff,strlen(buff)*sizeof(char));
        if(p != strlen(buff)*sizeof(char)){
            exit_seq("write failed");
        }
        close(fd[1]);
    }else{
        close(fd[1]);
        char read_buff[100] = {'\0'};
        ssize_t k = read(fd[0],read_buff,100*sizeof(char));
        if(k != strlen(read_buff)*sizeof(char)){
            exit_seq("read failed");
        }
        printf("string read from child pid %d : %s\n",getpid(),read_buff);
        close(fd[0]);
    }
    return 0;
}