#include<stdlib.h>
#include<stdio.h>
#include<string.h>
#define N 26

typedef struct TrieNode{
    char info;
    trie* child[N];
    int data;
} trie;

trie* trie_make(char info){
    trie* node=(trie*)calloc(1,sizeof(trie));
    for(int i=0;i<N;i++){
        node->child[i]=NULL;
    }
    node->data=0;
    return node;
}

void free_trie(trie* node){
    for(int i=0;i<N;i++){
        if(node->child[i]!=NULL){
            free_trie(node->child[i]);
        }
        else{
            continue;
        }
    }

    free(node);
}


trie * trieinsert(trie* root,char* word){
    trie* temp=root;
    for(int i=0;word[i]!='\0';i++){
        int index=(int)word[i]-'a';
        if(temp->child[index]==NULL){
            temp->child[index]=trie_make(word[i]);
        }
        else{
        
        }
        temp=temp->child[index];

    }
    temp->data=1;
    return root;
}

int search_trie(trie* flag,char* word){
    
}

