#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#define SUCCESS 0
#define FAILURE 1
static inline void exit_seq(char *a){
    fprintf(stderr,"%s\n",a);
    exit(1);
}
int scan_and_send(int *fd){
    char a[100] = {'\0'};
    printf("enter the string in pid-%d : ",getpid());
    scanf("%s",a);
    int p = write(fd[1],a,strlen(a)*sizeof(char));
    if(p != strlen(a)*sizeof(char)){
        return FAILURE;
    }
    return SUCCESS;
}
int receive_and_print(int *fd){
    char a[100] = {'\0'};
    int p = read(fd[0],a,100*sizeof(char));
    if(p != strlen(a)*sizeof(char)){
        return FAILURE;
    }
    printf("string received on pid-%d : %s\n",getpid(),a);
    return SUCCESS;
}
int main(void){
    int fd1[2],fd2[2],s1,s2;
    s1 = pipe(fd1);s2 = pipe(fd2);
    if(!(s1 == 0 && s2 == 0)){
        exit_seq("pipe creation failed");
    }
    int x = -1;
    printf("send string from [parent(1)/child(0)] : ");
    int s3 = scanf("%d",&x);
    if(s3 != 1){
        exit_seq("enter a valid number");
    }
    if(x < 0 || x > 1){
        exit_seq("enter 0 or 1 only");
    }
    int cid = fork();
    if(cid==0){
        close(fd1[1]);close(fd2[0]);
        switch (x){
            case 1:
                if(receive_and_print(fd1) == FAILURE){
                    exit_seq("read failed");
                }
                break;
            case 0:
                if(scan_and_send(fd2) == FAILURE){
                    exit_seq("write failed");
                }
                break;
            default:
                exit_seq("invalid option");
                break;
        }
        close(fd2[1]);close(fd1[0]);
    }else{
        close(fd2[1]);close(fd1[0]);
        switch (x){
            case 0:
                if(receive_and_print(fd2) == FAILURE){
                    exit_seq("read failed");
                }
                break;
            case 1:
                if(scan_and_send(fd1) == FAILURE){
                    exit_seq("write failed");
                }
                break;
            default:
                exit_seq("invalid option");
                break;
        }
        close(fd1[1]);close(fd2[0]);
    }
    return 0;
}