#include <stdio.h>  
#include <stdlib.h>  

struct Node{
    int data;
    struct Node* leftNode,*rightNode;
};

struct Node* createNode(int val){
    struct Node* temp=(struct Node*)malloc(sizeof(struct Node));
    temp->data=val;
    temp->leftNode=temp->rightNode=NULL;
    return temp;
}

struct Node* insert(struct Node* rootNode,int val){
    if(rootNode==NULL) return createNode(val);
    if(val<rootNode->data){
        rootNode->leftNode=insertRec(rootNode->leftNode,val);

    }
    else if(val>rootNode->data){
        rootNode->rightNode=insertRec(rootNode->rightNode,val);

    }
    return rootNode;
}


struct Node* findMin(struct Node* node){
    while(node->leftNode!=NULL){
        node=node->leftNode;
    }
    return node;
}
struct Node* deleteNode(struct Node* root,int data){
    if(root==NULL) return NULL;
    if(data<root->data){
        root->leftNode=deleteNode(root->leftNode,data);

    }
    else if(data>root->data){
        root->rightNode=deleteNode(root->rightNode,data);
    }
    else{
        if(root->leftNode==NULL && root->rightNode==NULL){
            return NULL;
        }
        else if(root->leftNode==NULL) return root->rightNode;
        else if (root->rightNode==NULL) return root->leftNode;

        struct Node* succ=findMin(root->rightNode);
        root->data=succ->data;
        root->rightNode=deleteNode(root->rightNode,succ->data);
    }
    return root;
    
}




