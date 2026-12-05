#include<stdio.h>
#include<stdlib.h>
#define MAX 100
int arr[5];
int n=5;
int front=-1;
int rear=-1;



typedef struct Element{
    int data;
    int p;
} ele;


typedef struct PQ{
    ele arr[MAX];
    int size;

} pq;


void insert(pq* q,int data,int p){
    if(q->size==MAX){
        return;
    }
    q->arr[q->size].data=data;
    q->arr[q->size].p=p;
    q->size++;

}


int deque(pq* q){
    if(q->size==0) return-1;
    int index=0;
    for(int i=1;i<q->size;i++){
        if(q->arr[i].p<q->arr[index].p){
            index=i;
        }
    }
    int data=q->arr[index].data;
    for(int i=index;i<q->size-1;i++){
        q->arr[i]=q->arr[i+1];
    }
    q->size--;
    return data;
}

void insert(int val){
    if(rear==n-1){
        exit(1);
    }
    else{
        if(front==-1 && rear==-1){
            front=0;
            rear=0;
        }
        else{
            rear=rear+1;
        }
        arr[rear]=val;
    }

}

void extract(){
    if(front==-1){
        return;
    }
    else{
        int val=arr[front];
        if(front==rear){
            front=-1;
            rear=-1;
        }
        else{
            front+=1;
        }
    }
}