#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
static inline void exit_seq(char* restrict a){
    fprintf(stderr,"%s\n",a);
    exit(1);
}
static inline void setup_file_disc(char choice,int fd_to_set,int desired_fd){
    int fd2 = -1;
    switch(choice){
        case 'a':
            fd2 = dup(fd_to_set);
            break;
        case 'b':
            fd2 = dup2(fd_to_set,desired_fd);
            break;
        case 'c':
            fd2 = fcntl(fd_to_set,F_DUPFD,desired_fd);
            break;
        default:
            exit_seq("please choose between a/b/c");
            break;
    }
    if(fd2 < 0 || fd2 != desired_fd){
        exit_seq("duplication failed");
    }
}
int main(void){
    char choice = '\0';
    printf("choose method of duplication [dup(a)/dup2(b)/fcntl(c)] : ");
    scanf("%c",&choice);
    int fd[2];
    int s1 = pipe(fd);
    if(s1 != 0){
        exit_seq("pipe creation failed");
    }
    int x = fork();
    if(x != 0){
        close(fd[0]);
        close(STDOUT_FILENO);
        setup_file_disc(choice,fd[1],STDOUT_FILENO);
        char *args_ls[] = {"ls","-l",NULL};
        execvp("ls",args_ls);
        close(fd[1]);
        exit_seq("execvp in ls failed");
    }else{
        close(STDIN_FILENO);
        close(fd[1]);
        setup_file_disc(choice,fd[0],STDIN_FILENO);
        char *args_wc[] = {"wc",NULL};
        execvp("wc",args_wc);
        close(fd[0]);
        exit_seq("execvp in wc failed");
    }
    return 0;
}