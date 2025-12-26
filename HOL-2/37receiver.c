#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>
#define DEFAULT_MODE 0644
static inline void exit_seq(char* restrict a){
    fprintf(stderr,"%s\n",a);
    _exit(1);
}
int main(void){
    const char file_name[] = "fifo_file.fifo";
    int fd_fifo = open(file_name,O_EXCL | O_RDWR | O_ASYNC,DEFAULT_MODE);
    if(fd_fifo < 0){
        exit_seq("fifo file not present");
    }
    char out[100] = {'\0'};
    do{
        memset(out,'\0',100*sizeof(char));
        if(read(fd_fifo,out,100*sizeof(char)) <= 0){
            unlink(file_name);
            exit_seq("read failed");
        }
        printf("-> %s",out);
    }while(strcmp(out,"bye\n") != 0);
    close(fd_fifo);
    unlink(file_name);
    return 0;
}