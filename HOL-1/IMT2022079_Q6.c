/*
* name - Abhinav Kumar
* roll number - IMT2022079
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#define MAX_STR_LEN 1000
int main(void){
    char *buff = (char*)malloc(sizeof(char)*MAX_STR_LEN);
    int p = read(STDIN_FILENO,buff,MAX_STR_LEN*sizeof(char));
    write(STDOUT_FILENO,buff,p*sizeof(char));
    return 0;
}