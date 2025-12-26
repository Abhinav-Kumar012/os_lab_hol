#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/select.h>
#include <fcntl.h>
#include <sys/time.h>
#include <signal.h>
#define DEFAULT_MODE 0644
static inline void exit_seq(char* restrict a){
    fprintf(stderr,"%s\n",a);
    _exit(1);
}
int main(void){
    char fifo_file_name[] = "fifo_file.fifo";
    if(mkfifo(fifo_file_name,DEFAULT_MODE) != 0){
        exit_seq("fifo file not created (failed)");
    }
    int fd_fifo = -1;
    if((fd_fifo = open(fifo_file_name,O_EXCL | O_RDWR,DEFAULT_MODE)) < 0){
        exit_seq("open failed");
    }
    int x = -1;
    if((x = fork()) < 0){
        unlink(fifo_file_name);
        exit_seq("fork failed");
    }
    if(x != 0){
        char inp[100] = {'\0'};
        printf("enter a string here from pid-%d : ",getpid());
        scanf("%99s",inp);
        if(write(fd_fifo,inp,strlen(inp)*sizeof(char)) != strlen(inp)*sizeof(char)){
            unlink(fifo_file_name);
            exit_seq("write failed");
        }
    }else{
        char out[100] = {'\0'};
        fd_set read_fd_s;
        FD_ZERO(&read_fd_s);
        FD_SET(fd_fifo,&read_fd_s);
        struct timeval t_10_sec = {
            .tv_sec = 10,
            .tv_usec = 0
        };
        int ret = -1;
        if((ret = select(fd_fifo + 1,&read_fd_s,NULL,NULL,&t_10_sec)) == -1){
            unlink(fifo_file_name);
            kill(getppid(),SIGKILL);
            exit_seq("select failed");
        }
        if(ret == 0){
            printf("\ntimeout occured\n");
            kill(getppid(),SIGKILL);
            unlink(fifo_file_name);
        }else{
            if(read(fd_fifo,out,100*sizeof(char)) <= 0){
                exit_seq("read failed");
            }
            printf("string received in pid-%d: %s\n",getpid(),out);
            unlink(fifo_file_name);
        }
    }
    return 0;
}