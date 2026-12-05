#include<stdio.h>
#include<stdlib.h>
#include<string.h>

struct Student{
    int age;
    char* email;
    char* comp;
};


struct Graduate{
    char* deg;
    char* college;
    struct Student s;
    
};


void printAge(struct Graduate *g1){
    printf("Age:%d\n",g1->s.age);
}

int main(){
    struct Student s1={20,"abc","abc"};
    // s1.age=20
    // s1.email="pawan@gmail.com";
    // s1.comp="abc";

    // struct Student s2={20,"abc","abc"};
    
    // if(s1.age == s2.age && strcmp(s1.email, s2.email) == 0 &&
    //    strcmp(s1.comp, s2.comp) == 0){
    //     printf("True");
    // }
    // else{

    // }
    // struct Student s3=s1;
    // printf("Age:%d\n",s3.age);
    // s1.age=30;
    // printf("Age:%d\n",s1.age);
    // printf("Age:%d\n",s3.age);


    struct Graduate g1={"B","ABC",s1};
    printf("Age:%d\n",g1.s.age);
    printf("Email:%s\n",g1.college);


    struct Graduate *g2=&g1;
    printf("Age:%d\n",g2->s.age);
    printf("Email:%s\n",g2->college);
    printAge(&g1);
    
    return 0;
}