/*
* name - Abhinav Kumar
* roll number - IMT2022079
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/select.h>
#include <sys/time.h>
int main(void){
    struct timeval t;
    t.tv_sec = 10;
    t.tv_usec = 0;
    fd_set fd;
    FD_ZERO(&fd);
    FD_SET(STDIN_FILENO,&fd);
    int stat = select(1,&fd,NULL,NULL,&t);
    if(stat == 0){
        printf("Time out\n");
    }else if(stat == -1){
        printf("failure\n");
    }else{
    	char p[400] = {" "};
    	scanf("%s",p);
        printf("success\n");
    }
    return 0;
}
