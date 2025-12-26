#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/resource.h>
static inline void exit_seq(char* restrict a){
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
int main(void){
	struct rlimit lim;
	print_lim(&lim,RLIMIT_AS,"Size of virtual memory");
	print_lim(&lim,RLIMIT_CORE,"Size of core file");
	print_lim(&lim,RLIMIT_CPU,"Limit on CPU time");
	print_lim(&lim,RLIMIT_DATA,"Size of Data segment of process");
	print_lim(&lim,RLIMIT_FSIZE,"Size of files that the process can create");
	print_lim(&lim,RLIMIT_LOCKS,"Limit on the number of locks");
	print_lim(&lim,RLIMIT_MEMLOCK,"Max no of bytes in memory that may be locked");
	print_lim(&lim,RLIMIT_NICE,"Max nice value");
	print_lim(&lim,RLIMIT_NOFILE,"Maximum no. file descriptors");
	print_lim(&lim,RLIMIT_NPROC,"Number of extant processes for the real user id of the process");
	print_lim(&lim,RLIMIT_RTPRIO,"Max real time priority");
	print_lim(&lim,RLIMIT_RTTIME,"Max CPU time for a real time process");
	print_lim(&lim,RLIMIT_SIGPENDING,"Max no of queued signals for the real user ID of the calling process");
	print_lim(&lim,RLIMIT_STACK,"Max size of the process stack");
	return 0;
}