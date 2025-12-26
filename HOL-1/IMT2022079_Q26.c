/*
* name - Abhinav Kumar
* roll number - IMT2022079
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
int main(void){
    char choice = 'p';
    printf("please choose [execl(a)/execlp(b)/execle(c)/execv(d)/execvp(e)] : ");
    scanf("%c",&choice);
    char *args[3] = {"ls","-Rl",NULL};
    int stat = -1;
    switch (choice){
        case 'a':
            stat = execl("/bin/ls","ls","-lR",NULL);
            break;
        case 'b':
            stat = execlp("ls","ls","-lR",NULL);
            break;
        case 'c':
            stat = execle("/bin/ls","ls","-lR",NULL,__environ);
            break;
        case 'd':
            stat = execv("/bin/ls",args);
            break;
        case 'e':
            stat = execvp("ls",args);
            break;
        default:
            printf("please choose from a/b/c/d/e\n");
            exit(1);
            break;
    }
    if(stat < 0){
        printf("exec failed\n");
        exit(1);
    }
    return 0;
}