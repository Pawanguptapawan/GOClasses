#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
#define V 4

void init(int arr[][V]){
    for(int i=0;i<V;i++){
        for(int j=0;j<V;j++){
            arr[i][j]=0;
        }
    }
}


typedef struct Node{
    int data;
    struct Node* next;
} node;

typedef struct Graph{
    int vertex;
    struct Node** adj;
} graph;

node* createNode(int data){
    node* newNode=(node*)malloc(sizeof(node));
    newNode->data=data;
    newNode->next=NULL;
    return newNode;
}

graph* createGraph(int v){
    graph* g=(graph*)malloc(sizeof(graph));
    g->vertex=v;
    g->adj=(node**)malloc(sizeof(node*));
    for(int i=0;i<v;i++){
        g->adj[i]=NULL;
    }
    return g;
}

void addEdge(graph* g,int src,int dest){
    node* newNode=createNode(dest);
    if(g->adj[src]==NULL){
        g->adj[src]=newNode;
    }
    else{
        node* temp=g->adj[src];
        while(temp->next!=NULL){
            temp=temp->next;
        }
        temp->next=newNode;
    }

}

typedef struct Queue{
    int *items;
    int front;
    int rear;
    int cap;
} queue;

queue* createQueue(int cap){
    queue* q=(queue*)malloc(sizeof(queue));
    q->cap=cap;
    q->front=0;
    q->rear=-1;
    q->items=(int*)malloc(cap*sizeof(int));
    return q;
}


void enqueue(queue* q,int val){
    if(q->rear==q->cap-1) return;
    q->rear++;
    q->items[q->rear]=val;
}

int dequeue(queue* q){
    if(q->front>q->rear) return -1;
    int val=q->items[q->front];
    q->front++;
    return val;
}

bool isEmpty(queue* q){
    return q->front>q->rear;
}



void BFS(graph* g,int src){
    bool* visited=(bool*)malloc(g->vertex*sizeof(bool));
    for(int i=0;i<g->vertex;i++){
        visited[i]=false;
    }
    queue* q=createQueue(g->vertex);
    visited[src]=true;
    enqueue(q,src);
    while(!isEmpty(q)){
        int currentIndex=dequeue(q);
        printf("%d",currentIndex);
        node* temp=g->adj[currentIndex];
        while(temp!=NULL){
            int neigh=temp->data;
            if(!visited[neigh]){
                visited[neigh]=true;
                enqueue(q,neigh);
            }
            temp=temp->next;
        }

    }
    free(visited);
}



node* newNode(int dest){
    node* n=(node*)malloc(sizeof(node));
    n->data=dest;
    n->next=NULL;
    return n;
}

graph* createGraph(int v){
    graph* g=(graph*)malloc(sizeof(graph));
    g->vertex=v;


}


void DFS(graph* g,int src){

}








