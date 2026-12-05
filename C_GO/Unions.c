#include<stdio.h>
#include<string.h>
#include<stdlib.h>

union Student{
    int age;
    char* college;
    char* deg;

};

union Graduate{
    int experience;
    union Student *s;
};


void printAge(union Graduate *g1){
    printf("Age:%d\n",g1->s->age);
}

int main(){
    union Student s1 = {.age = 20, .college = "Abc", .deg = "B"};
    // printAge(&s1);
    // printf("College:%s\n",s1.college);
    // printf("Degree:%s\n",s1.deg);
    union Student *s2=&s1;
    // printAge(s2);
    // printf("College:%s\n",s2->college);
    // printf("Degree:%s\n",s2->deg);
    // union Student s3=s1;
    // printAge(&s3);
    // printf("College:%s\n",s3.college);
    // printf("Degree:%s\n",s3.deg);
    union Graduate g1={.experience=5,.s=s2};
    printf("Experience:%d\n",g1.experience);
    printAge(&g1);
    return 0;
}