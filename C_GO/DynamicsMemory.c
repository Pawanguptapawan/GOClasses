#include<stdio.h>
#include<stdlib.h>
#include<math.h>



// malloc ->  void* malloc(size_t size);     size_t is unsinged 
// calloc -> void* calloc(size_t num, size_t size) 
// realloc -> void* realloc(void* ptr,size_t size);
// free
// Memory leak : memory which hasnot been freed, there is no way to access ot free it now. 
// void func(){
// char *ch=malloc(10);
// }
// main{
// func();
// x=malloc(8);
// x=malloc(4);
//}


// dangling pointer : points to memory that has already been freed.

char * func(){
    int *x=malloc(10);
    free(x);
    *x=5; // dangling pointer issue.
    
}


int *Add(int *a,int *b){
    int *result=malloc(sizeof(int));
    *result=*a+*b;
    return result;
}


int main(){
    // int *a=(int*)malloc(sizeof(int)*4);
    // int n;
    // scanf("%d",&n);
    // int *a=(int*)malloc(n*sizeof(int));
    // for(int i=0;i<n;i++){
    //     printf("%d\n",a[i]);
    // }
    

    // int* b=(int*)realloc(a,5*sizeof(int));   // (int*)realloc(NULL,n*sizeof(int));
    // for(int i=0;i<5;i++){
    //     printf("%d\n",a[i]);
    // }
    // free(a);
    // free(b);

    // *a=10;
    // *(a+1)=20;
    // printf("%d\n",a[1]);
    // free(a);
    // printf("%d\n",a[1]);

    // int *p=(int*) calloc(3,sizeof(int));
    
    // int *w=(int*) realloc()

    // int a=2;
    // int b=2;
    // int *c=Add(&a,&b);
    // printf("%d\n",*c);
    // free(c);
    // return 0;
    // srand(time(NULL));
    double x=(double)rand()/RAND_MAX;
    printf("%lf",x);


    








}