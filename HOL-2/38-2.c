#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <fcntl.h>
#include <sys/stat.h>
#define DEFAULT_MODE 0644
static inline void exit_seq(char* restrict a){
    fprintf(stderr,"%s\n",a);
    exit(1);
}
int main(void){
    const char sender_buf_fifo[] = "rec.fifo",rec_buf_fifo[] = "send.fifo";
    if(mkfifo(sender_buf_fifo,DEFAULT_MODE) != 0){
        exit_seq("fifo file not created");
    }
    int sender_fifo_fd = -1,receiver_fifo_fd = -1;
    if((sender_fifo_fd = open(sender_buf_fifo,O_RDWR | O_EXCL,DEFAULT_MODE)) < 0){
        unlink(sender_buf_fifo);
        exit_seq("sender open failed");
    }
    sleep(10); // for other process to start
    if((receiver_fifo_fd = open(rec_buf_fifo,O_RDWR | O_EXCL | O_NONBLOCK,DEFAULT_MODE)) < 0){
        unlink(sender_buf_fifo);
        exit_seq("receiver open failed");
    }
    char in[100] = {'\0'},out[100] = {'\0'};
    int f1 = fcntl(STDIN_FILENO,F_GETFL,0);
    if(f1 == -1 ){
        unlink(sender_buf_fifo);
        exit_seq("flag fetch failed");
    }
    if(fcntl(STDIN_FILENO,F_SETFL,f1 | O_NONBLOCK) == -1){
        unlink(sender_buf_fifo);
        exit_seq("non blocking failed");
    }
    while(strcmp(out,"bye\n") != 0 && strcmp(in,"bye\n") != 0){
        memset(out,'\0',100*sizeof(char));
        memset(in,'\0',100*sizeof(char));
        int s1 = read(receiver_fifo_fd,out,100*sizeof(char));
        if(s1 > 0){
            write(STDOUT_FILENO,out,s1);
        }
        int s2 = read(STDIN_FILENO,in,100*sizeof(char));
        if(s2 > 0){
            write(sender_fifo_fd,in,s2);
        }
    }
    close(sender_fifo_fd);close(receiver_fifo_fd);
    unlink(sender_buf_fifo);
    return 0;
}