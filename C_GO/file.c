#include<stdio.h>
#include<stdlib.h>

int main(){
    FILE *f;
    char buff[1000];
    f=fopen("stack.c","r");
    while(fscanf(f,"%s",buff)!=EOF){
        printf("%s",buff);
    }
    fclose(f);



}