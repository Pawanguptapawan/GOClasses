#include<stdio.h>
#include<stdlib.h>
#include<string.h>

struct Car{
    char brand[50];
    int year;
};

int main(){

    int *ptr=malloc(5*sizeof(int));
    if(ptr==NULL) return 1;
    // for(int i=0;i<5;i++){
    //     ptr[i]=i+1;
    // }
    // for(int i=0;i<5;i++){
    //     printf("ptr[%d]=%d\n", i, ptr[i]);
    // }
    // free(ptr);

    // int *ptr=(int*)calloc(5,sizeof(int));
    // for(int i=0;i<5;i++){
    //     printf("%d\n",ptr[i]);
    // }
    // printf("%zu bytes reallocated at address %p \n", sizeof(ptr), (void*)ptr);

    int* ptr2=realloc(ptr, 6*sizeof(int));
    // if(ptr2==NULL){
    //     free(ptr);
    //     return 1;
    // }
    // printf("%zu bytes reallocated at address %p \n", sizeof(ptr2), (void*)ptr2);
    // return 0;

    struct Car *car=(struct Car*)malloc(sizeof(struct Car));
    if(car==NULL) return 1;
    strcpy(car->brand, "Toyota");
    car->year=2020;
    printf("Brand: %s\n", car->brand);
  printf("Year: %d\n", car->year);
  free(car);
  free(ptr);
  free(ptr2);



}