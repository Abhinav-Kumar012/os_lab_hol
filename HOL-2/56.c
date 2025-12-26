#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/types.h>
#include <time.h>
long long get_time(){
    unsigned long long dst;
    __asm__ __volatile__("rdtsc" : "=A"(dst));
    return dst;
}
int main(void){
    long long start, end;
    start = get_time();
    for (int i = 0; i < 100; i++){
        getppid();
    }
    end = get_time();
    long long duration = end - start;
    printf("Time taken for 100 getppid system calls: %f seconds\n", (double)duration / (double)CLOCKS_PER_SEC);
    return 0;
}