/*
* name - Abhinav Kumar
* roll number - IMT2022079
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#define MAX_STR_LEN 10000
#define DEFAULT_MODE 0644
int main(int argc,char* argv[]){
    if(argc != 2){
        printf("please use the command %s <file name to open> (must exist or program will fail)\n",argv[0]);
        exit(1);
    }
    mode_t mode = DEFAULT_MODE;
    int fd = open(argv[1],O_EXCL | O_RDWR,mode);
    if(fd == -1){
        printf("file : %s dosent exist\n",argv[1]);
        exit(1);
    }
    printf("please select wether to read or write [r/w]: ");
    char x = 'p';
    scanf("%c",&x);
    char *buff = (char *)malloc(MAX_STR_LEN*sizeof(char));
    if(x == 'r'){
        read(fd,buff,MAX_STR_LEN*sizeof(char));
        printf("%s\n",buff);
    }else if(x == 'w'){
        char *gbg = NULL;
        size_t garbage = 0;
        (void)getline(&gbg,&garbage,stdin);
        size_t n = MAX_STR_LEN;
        int p = getline(&buff,&n,stdin);
        write(fd,buff,p*sizeof(char));
    }else{
        printf("please choose in r or w");
    }
    free(buff);
    close(fd);
    return 0;
}