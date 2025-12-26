#include <pthread.h>
#include <stdio.h>
void *show_thread_id(void){
    printf("thread id : %ld\n",pthread_self());
}
int main(void){
    pthread_t t1, t2, t3;
    pthread_create(&t1, NULL, (void *)show_thread_id, NULL);
    pthread_create(&t2, NULL, (void *)show_thread_id, NULL);
    pthread_create(&t3, NULL, (void *)show_thread_id, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);
    return 0;
}