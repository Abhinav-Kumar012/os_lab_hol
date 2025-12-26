/*
* name - Abhinav Kumar
* roll number - IMT2022079
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
int main(int argc,char* argv[]){
    if(argc != 2){
        printf("command to use : %s <file name>\n",argv[0]);
        exit(1);
    }
    int fd = open(argv[1],O_EXCL | O_RDONLY);
    if(fd < 0){
        printf("file not found\n");
        exit(1);
    }
    close(fd);
    struct stat info;
    int status = stat(argv[1],&info);
    printf("Inode : %lu\nNumber of hard links: %lu\nUID : %u\nGID : %u\nSize : %ld\nBlock Size : %ld\nNumber of Blocks : %ld\nTime of last Access : %ld\nTime of last Modification : %ld\nTime of last Change : %ld\n",info.st_ino,info.st_nlink,info.st_uid,info.st_gid,info.st_size,info.st_blksize,info.st_blocks,info.st_atime,info.st_mtime,info.st_ctime);
    return 0;
}