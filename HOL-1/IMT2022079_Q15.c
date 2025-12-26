/*
* name - Abhinav Kumar
* roll number - IMT2022079
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
int main(void){
    int no_of_env = sizeof(__environ)/sizeof(__environ[0]);
    for(int i=0;i<no_of_env;i++){
        printf("%s\n",__environ[i]);
    }
    return 0;
}