#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
static inline void exit_seq(char* restrict a){
    fprintf(stderr,"%s\n",a);
    _exit(1);
}
int main(void){
    long max_open_fds  = sysconf(_SC_OPEN_MAX);
    if(max_open_fds < 0){
        exit_seq("sysconf failed");
    }
    int fd[2];
    if(pipe(fd) != 0){
        exit_seq("pipe failed");
    }
    int pipe_buf_size = -1;
    if((pipe_buf_size = fcntl(fd[1],F_GETPIPE_SZ)) < 0){
        exit_seq("fcntl failed");
    }
    close(fd[0]);close(fd[1]);
    printf("max open files : %ld\nsize of pipe buffer : %d\n",max_open_fds,pipe_buf_size);
    return 0;
}