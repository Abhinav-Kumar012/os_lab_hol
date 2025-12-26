#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
void kill_sig_parent(){
    int ppid = getppid();
    kill(ppid,SIGKILL);
    exit(1);
}
int main(void){
    int fd[2];
    int stat = pipe(fd);
    if(stat != 0){
        (void)printf("pipe creation failed\n");
        exit(1);
    }
    int x = fork();
    if(x==0){
        close(fd[0]);
        char a[100];
        (void)printf("write to pipe in child [enter a string] : ");
        int s = scanf("%s",a);
        if(s != 1){
            printf("invalid input\n");
            kill_sig_parent();
        }
        int s1 = write(fd[1],a,strlen(a)*sizeof(char));
        if(s1 != strlen(a)*sizeof(char)){
            (void)printf("write to pipe failed\n");
            exit(1);
        }
        close(fd[1]);
    }else{
        close(fd[1]);
        char b[100] = {'\0'};
        int s2 = read(fd[0],b,100*sizeof(char));
        if(s2 != strlen(b)*sizeof(char)){
            (void)printf("read from pipe failed\n");
            exit(1);
        }
        (void)printf("the string from parent : %s\n",b);
        close(fd[0]);
    }
    return 0;
}