/*
* name - Abhinav Kumar
* roll number - IMT2022079
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#define DEFAULT_MODE 0644
#define STR_LEN 10
int main(int argc,char* argv[]){
    if(argc != 2){
        printf("command to use : %s <name of file>\n",argv[0]);
        exit(1);
    }
    int fd = open(argv[1],O_CREAT | O_RDWR,DEFAULT_MODE);
    if(fd < 0){
        printf("please dont give name of existing file but a new one\n");
        exit(1);
    }
    char arr[STR_LEN] = "hi_hello0\0";
    int s1 = write(fd,arr,STR_LEN*sizeof(char));
    int s = lseek(fd,10L,SEEK_END);
    int s2 = write(fd,arr,STR_LEN*sizeof(char));
    close(fd);
    if(!(s1 == STR_LEN*sizeof(char) && s2 == STR_LEN*sizeof(char))){
        printf("write failed\n");
        exit(1);
    }
    printf("lseek return value = %d\n",s);
    return 0;
}
