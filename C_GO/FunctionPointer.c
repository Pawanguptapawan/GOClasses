#include<stdio.h>
#include<string.h>
#include<stdbool.h>
#include<stdlib.h>

int Add(int a,int *b,int **c){
    int x,y;
    **c+=1; //*c=5
    x=**c; //x=5
    *b+=2; // *b=7
    y=*b; //y=7
    a+=3; //7
    return a+x+y;
}



// int swap(int* a,int* b){
//     int temp=*a;
//     *a=*b;
//     *b=temp;
// }

void swap(int **x,int i,int j){
    int *temp;
    temp=x[i];
    x[i]=x[j];
    x[j]=temp;
}

int main(){
    // int (*p)(int,int); // Function pointer
    // p=&Add; // function name will return us pointer
    // int c=(*p)(2,3); //derefere ncing and executing the function;
    // printf("%d",c);
    // int a=2;
    // int b=3;
    // swap(&a,&b);
    // printf("%d-%d",a,b);
    // char* s="Pawan"
    // char *p="Pawan";
    // bool res=strcmp(s,p);
    // printf("%d",res);
    // free(s);
    // free(p);

    //char s[]="Pawan";
   // char* t="Pawan";
    //s[0]="R"; // we can change this because it is in array format
    // t[0]="R"; // we can not change this because it is unmutble string format

    // char* s="Pawan";
    // char* p="pawan";
    // if(s>p) printf("-1");
    // else if(s<p) printf("1"); // it will print because p=97 and P=65 so p>P
    // else printf("0");

    // int a=100;
    // int *p=&a;
    // int **q=&p;
    // printf("%d-%d-%d",a,*p,**q);
    // free(p);
    // free(q);


    // int a=4;
    // int *b=&a;
    // int **c=&b;
    // printf("%d",Add(a,b,c));

    // free(b);
    // free(c);

    // i <- p <- q
    // j <- q

    int *(*(*fp1)(int))[10]; // fpi is pointer to function takes int as argument and return pointer to array of 10 int pointers.

    int (*apa[5])[10]; // apa is an array of 5 pointers to array of 10 integers;

    // int *a[] -> array[] of pointer to int
    // int (*a)[]-> pointer to array[] of int
    // int *(*a)()->pointer to a function which return pointer to int
    // int *((a())[])() -> funcition which return arrayof funtions that return pointer to int;
    // int (*(*a())[])()-> function which return pointer to array of pointers to functions which returns pointer to int
    // int *(*(*a[])())[]-> array of pointer to function which return pointer of array of pointer to int

    int a[6]={1,2,3};
    int (*p)[6]=&a;
    int *arr[3]={a,a+2,a+4};
    p[0][2]=5;
    swap(arr,1,2);
    printf("%d\n",*arr[2]);


    


    
    return 0;
}