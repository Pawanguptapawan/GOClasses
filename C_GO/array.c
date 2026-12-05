#include<stdio.h>
#include<stdlib.h>


int a=100;
void display();

// void update(int index,int value,int *arr){
//     arr[index]=value;
// }



void insert(int value,int *arr,int *size,int *cap){
    if(*size<*cap){
        arr[*size]=value;
        (*size)++;
    }
    else{
        arr=realloc(arr,(*cap)*2*sizeof(int));
        if(arr==NULL){
            return;
        }
        arr[*size]=value;
        (*size)++;
        (*cap)*=2;
        
    }
}

void delete(int index,int *arr,int *size){
    for(int i=index;i<*size-1;i++){
        arr[i]=arr[i+1];
    }
    (*size)--;
}

int main(){
    
    // int cap=5;
    // int size=3;
    // int *arr=(int*) malloc(cap*sizeof(int));
    // arr[0]=0;
    // arr[1]=2;
    // arr[2]=4;
    // update(2,6,arr);
    // printf("%d\n",arr[2]);
    // insert(8,arr,&size,&cap);
    // printf("%d\n",arr[3]);
    // delete(1,arr,&size);
    // printf("%d\n",arr[1]);

   printf("Initial count in array.c: %d\n", a);
    
    // Call function from the other file
    display(); 
    
    printf("Modified count in array.c: %d\n", a);
    return 0;
}