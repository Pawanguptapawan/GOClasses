#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<math.h>


int main(){
    char s[100];
    char dest[100];
    gets(s);
    // gets(dest);
    // printf("%d\n",strlen(s));
    
    // int result=strcmp(s,dest);
    // printf("%d\n",result);
    // puts(s);
    // printf("%s",strrev(s));
    // printf("%s",strupr(s));
    char* sub;
    sub=strstr(s,"llo");
    if(sub!=NULL){
        printf("%s",sub);

    }
    else{
        exit(0);
    }

    return 0;
}



