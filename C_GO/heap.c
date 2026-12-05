#include<stdio.h>
#include<stdlib.h>
#define MAX 100

typedef struct {
    int arr[MAX];
    int size;

} Heap;

void swap(int *a,int *b){
    int temp=*a;
    *a=*b;
    *b=temp;
}
