#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
static inline void exit_seq(char* restrict a){
    fprintf(stderr,"%s\n",a);
    _exit(1);
}
static inline void setup_file_disc(int fd_to_set,int desired_fd){
    int fd2 = dup2(fd_to_set,desired_fd);
    if(fd2 < 0 || fd2 != desired_fd){
        char message[100] = {'\0'};
        sprintf(message,"duplication failed with fd = %d and desired fd = %d",fd2,desired_fd);
        exit_seq(message);
    }
}
int main(void){
    int ls_to_grep_pipe[2];
    int stat1 = pipe(ls_to_grep_pipe);
    if(stat1 != 0){
        exit_seq("pipe creation failed");
    }
    int x = -1;
    if((x = fork()) == -1){
        exit_seq("fork failed");
    }
    if(x!=0){
        close(ls_to_grep_pipe[0]);
        close(STDOUT_FILENO);
        setup_file_disc(ls_to_grep_pipe[1],STDOUT_FILENO);
        char *args_ls[] = {"ls","-l",NULL};
        execvp("ls",args_ls);
        close(ls_to_grep_pipe[1]);
        exit_seq("ls failed");
    }else{
        close(STDIN_FILENO);
        int grep_to_wc_pipe[2];
        int stat2 = pipe(grep_to_wc_pipe);
        if(stat2 != 0){
            exit_seq("pipe failed");
        }
        int y = -1;
        if((y = fork()) == -1){
            exit_seq("fork failed");
        }
        if(y!=0){
            close(STDOUT_FILENO);
            close(ls_to_grep_pipe[1]);close(grep_to_wc_pipe[0]);
            setup_file_disc(ls_to_grep_pipe[0],STDIN_FILENO);setup_file_disc(grep_to_wc_pipe[1],STDOUT_FILENO);
            char *args_grep[] = {"grep","^d",NULL};
            execvp("grep",args_grep);
            close(ls_to_grep_pipe[0]);close(grep_to_wc_pipe[1]);
            exit_seq("grep failed");
        }else{
            close(ls_to_grep_pipe[0]);close(ls_to_grep_pipe[1]);
            close(grep_to_wc_pipe[1]);
            setup_file_disc(grep_to_wc_pipe[0],STDIN_FILENO);
            char *args_wc[] = {"wc",NULL};
            execvp("wc",args_wc);
            close(grep_to_wc_pipe[0]);
            exit_seq("wc failed");
        }
    }
    return 0;
}