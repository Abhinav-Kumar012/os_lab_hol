#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/stat.h>
#define DEFAULT_MODE 0644
static inline void exit_seq(char* restrict a){
    fprintf(stderr,"%s\n",a);
    _exit(1);
}
int main(int argc,char* argv[]){
    if(argc != 2){
        int varlen = 35 + strlen(argv[0]);
        char *message = (char *)malloc(varlen*sizeof(char));
        sprintf(message,"command to use %s <file name>",argv[0]);
        exit_seq(message);
    }
    if(mknod(argv[1],__S_IFIFO | DEFAULT_MODE,0) != 0){
        exit_seq("fifo file creation failed");
    }
    return 0;
}