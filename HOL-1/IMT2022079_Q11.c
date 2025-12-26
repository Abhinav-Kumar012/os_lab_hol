/*
* name - Abhinav Kumar
* roll number - IMT2022079
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#define DEFAULT_MODE 0644
int main(int argc,char* argv[]){
    if(argc != 4){
        printf("command : %s <file to write to> <phrase 1> <phrase 2>\n",argv[0]);
        exit(1);
    }
    int fd = open(argv[1],O_CREAT | O_WRONLY,DEFAULT_MODE);
    if(fd < 0){
        printf("file error\n");
        exit(1);
    }
    printf("duplicate mode [dup(a)/dup2(b)/fcntl(c)] : ");
    char inp = 'p';
    int fd2 = fd + 5;
    scanf("%c",&inp);
    switch (inp){
        case 'a':
            fd2 = dup(fd);
            break;
        case 'b':
            fd2 = dup2(fd,fd2);
            break;
        case 'c':
            fd2 = fcntl(fd,F_DUPFD);
            break;
        default:
            printf("please choose from a/b/c\n");
            exit(1);
            break;
    }
    if(fd2 < 0){
        printf("duplication failed\n");
        exit(1);
    }
    int s1 = write(fd,argv[2],sizeof(char)*strlen(argv[2]));
    char new_line = '\n';
    write(fd,&new_line,sizeof(char));
    int s2 = write(fd2,argv[3],sizeof(char)*strlen(argv[3]));
    if(!(s1 == sizeof(char)*strlen(argv[2])&& s2 == sizeof(char)*strlen(argv[3]))){
        printf("write failed\n");
        exit(1);
    }
    return 0;
}