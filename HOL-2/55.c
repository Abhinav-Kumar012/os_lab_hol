/*
    * requires sudo previliges
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/resource.h>
static inline void exit_seq(char *a){
    fprintf(stderr,"%s\n",a);
    exit(EXIT_FAILURE);
}
static inline void print_lim(struct rlimit * restrict r,int lim_def,char * restrict desc){
    if(getrlimit(lim_def,r) == -1){
        exit_seq("getrlimit failed");
    }
    printf("%s : \n",desc);
    printf("soft limit - %lu\n",r->rlim_cur);
	printf("hard limit - %lu\n",r->rlim_max);
}
int main(){
    struct rlimit lim;
    print_lim(&lim,RLIMIT_NICE,"old limits");
    lim.rlim_cur = 2;
    lim.rlim_max = 3;
    if (setrlimit(RLIMIT_NICE, &lim) == -1){
        exit_seq("set limit failed");
    }
    print_lim(&lim,RLIMIT_NICE,"new limits");
    return 0;
}