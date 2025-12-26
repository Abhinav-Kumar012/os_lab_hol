#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#define DEFAULT_MODE 0644
static inline void exit_seq(char* restrict a){
    fprintf(stderr,"%s\n",a);
    exit(1);
}
int main(void){
    const char file_name[] = "fifo_file.fifo";
    if(mkfifo(file_name,DEFAULT_MODE) != 0){
        exit_seq("fifo creation failed");
    }
    int fd_fifo = open(file_name,O_RDWR | O_EXCL,DEFAULT_MODE);
    char inp[100] = {'\0'};
    do{
        memset(inp,'\0',100*sizeof(char));
        printf("-> ");
        fflush(stdout);
        int bytes_inp = read(STDIN_FILENO,inp,99*sizeof(char));
        if(write(fd_fifo,&inp,bytes_inp) != bytes_inp){
            unlink(file_name);
            exit_seq("write failed");
        }
    }while(strcmp(inp,"bye\n") != 0);
    close(fd_fifo);
    return 0;
}