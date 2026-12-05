#include<stdio.h>
#include<stdlib.h>

int stack[100];
int top=-1;
void push(int val){
    if(top==99){
        exit(1);
    }
    else{
    ++top;
    stack[top]=val;
    }

}

int pop(){
    if(top==-1){
        exit(1);
    }
    int data=stack[top];
    top--;
    return data;
}

void show(){
    for(int i=top;i>=0;i--){
        printf("%d\n",stack[i]);
    }

}

void peek(){
    if(top==-1){
        exit(1);
    }
    if (top==100){
        exit(1);
    }
    printf("%d\n",stack[top]);
}



