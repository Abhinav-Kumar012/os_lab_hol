/*
* name - Abhinav Kumar
* roll number - IMT2022079
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>
int main(int argc,char* argv[]){
    if(argc != 2){
        printf("command to use %s <file name>",argv[0]);
        exit(1);
    }
    struct stat info;
    int s1 = stat(argv[1],&info);
    if(s1!=0){
        printf("file not found!\n");
        exit(1);
    }
    switch (info.st_mode & __S_IFMT){
        case __S_IFDIR:
            printf("is a directory\n");
            break;
        case __S_IFCHR:
            printf("is charecter file\n");
            break;
        case __S_IFBLK :
            printf("is a block file\n");
            break;
        case __S_IFIFO :
            printf("is a fifo file\n");
            break;
        case __S_IFLNK :
            printf("is a link file\n");
            break;
        case __S_IFREG :
            printf("is a regular file\n");
            break;
        case __S_IFSOCK :
            printf("is a socket file\n");
            break;
        default:
            printf("unknown but -> mode = %d\n",info.st_mode);
            break;
    }
    return 0;
}