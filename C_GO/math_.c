#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<math.h>

int compare_ints(const void *a, const void *b) {
    int arg1 = *(const int *)a;
    int arg2 = *(const int *)b;
    return (arg1 > arg2) - (arg1 < arg2); // Safe against integer overflow
}

int main(){
    //  x=8.9;
    int arr[]={1,2,5,3,2};
    int n=sizeof(arr)/sizeof(arr[0]);
    qsort(arr,n,sizeof(int),compare_ints);
    for(int i=0;i<n;i++){
        printf("%d\n",arr[i]);
    }
    
}