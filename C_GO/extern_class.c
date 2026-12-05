#include<stdio.h>

int max=8;

extern int a;


void display(){
    a=50;
    printf(" inside of extern.c %d\n",a);
}

// int main(){
//     printf("inside the extern.c %d",a);
//     display_count();
//     printf("Modified in extern.");
// }




