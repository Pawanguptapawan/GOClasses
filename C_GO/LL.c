// #include <stdio.h>
// #include <stdlib.h>

// struct Node
// {
//     int data;
//     struct Node *next;
//     struct Node *prev;
// };

// struct DLL
// {
//     struct Node *head;
//     struct Node *tail;
// };

// struct Node *createNode(int data)
// {
//     struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
//     if (newNode == NULL)
//     {
//         exit(1);
//     }
//     newNode->data = data;
//     newNode->next = NULL;
//     newNode->prev = NULL;
//     return newNode;
// }

// void initialze(struct DLL *list)
// {
//     list->head = NULL;
//     list->tail = NULL;
// }

// void insertAtHead(struct DLL *list, int data)
// {
//     struct Node *newNode = createNode(data);
//     if (list->head == NULL)
//     {
//         list->head = newNode;
//         list->tail = newNode;
//     }
//     else
//     {
//         newNode->next = list->head;
//         list->head->prev = newNode;
//         list->head = newNode;
//     }
// }

// void insertAtEnd(struct DLL *list, int data)
// {
//     struct Node *newNode = createNode(data);
//     if (list->tail == NULL)
//     {
//         list->head = newNode;
//         list->tail = newNode;
//     }
//     else
//     {
//         newNode->prev = list->tail;
//         list->tail->next = newNode;
//         list->tail = newNode;
//     }
// }

// void insertAtPosition(struct DLL *list, int data, int position)
// {
//     if (position < 0)
//         return;
//     if (position == 0)
//     {
//         insertAtHead(list, data);
//         return;
//     }

//     if (list->head == NULL)
//     {
//         return;
//     }
//     struct Node *newNode = createNode(data);
//     struct Node *current = list->head;
//     for (int i = 0; i < position - 1; i++)
//     {
//         current = current->next;
//         if (current == NULL)
//         {
//             free(newNode);
//             return;
//         }
//     }
//     if (current->next == NULL)
//     {
//         insertAtEnd(list, data);
//         free(newNode);
//         return;
//     }

//     newNode->next = current->next;
//     newNode->prev = current;
//     current->next->prev = newNode;
//     current->next = newNode;
// }

// void deleteHead(struct DLL *list)
// {
//     if (list->head == NULL)
//     {
//         return;
//     }
//     struct Node *temp = list->head;
//     int data = temp->data;
//     if (list->head == list->tail)
//     {
//         list->head = NULL;
//         list->tail = NULL;
//     }
//     else
//     {
//         list->head = list->head->next;
//         list->head->prev = NULL;
//     }
//     free(temp);
// }

// void deleteTail(struct DLL *list)
// {
//     if (list->tail == NULL)
//     {
//         return;
//     }
//     int data = list->tail->data;
//     struct Node *temp = list->tail;

//     if (list->head == list->tail)
//     {
//         list->head = NULL;
//         list->tail = NULL;
//     }
//     else
//     {
//         list->tail->prev->next = NULL;
//         list->tail = list->tail->prev;
//     }
//     free(temp);
// }

// void destroyList(struct DLL *list)
// {
//     struct Node *current = list->head;
//     struct Node *next;
//     while (current != NULL)
//     {
//         next = current->next;
//         free(current);
//         current = next;
//     }
//     list->head = NULL;
//     list->tail = NULL;
//     printf("\nMemory cleanup complete.\n");
// }

// // void append(struct Node** head,int data){
// //     struct Node* newNode=(struct Node*)malloc(sizeof(struct Node));
// //     newNode->data=data;
// //     newNode->next=NULL;
// //     if(*head==NULL){
// //         *head=newNode;
// //         return;
// //     }
// //     struct Node* temp=*head;
// //     while(temp->next!=NULL){
// //         temp=temp->next;
// //     }
// //     temp->next=newNode;

// // }

// // void display(struct Node* head){
// //     struct Node* temp=head;
// //     while(temp!=NULL){
// //         printf("%d ",temp->data);
// //         temp=temp->next;
// //     }
// //     printf("\n");
// // }

// int main()
// {
//     struct Node *head = NULL;
//     int values[] = {1, 2, 3, 4, 5};
//     for (int i = 0; i < 5; i++)
//     {
//         append(&head, values[i]);
//     }
//     display(head);
// }



#include<stdio.h>>
#include<stdlib.h>
struct Node {
    int data;
    struct Node* next;
};

struct Node* head;
void insertAtStart(int item){
    struct Node* newNode=(struct Node*)malloc(sizeof(struct Node*));
    if(newNode==NULL) exit(0);
    if(head==NULL){
        head=newNode;
    }
    else{
        newNode->next=head;
        newNode->data=item;
        head=newNode;
    }
}


void insertAtEnd(int item){
    struct Node* newNode=(struct Node*)malloc(sizeof(struct Node*));
    if(newNode==NULL) exit(0);
    struct Node* temp=head;
    while(temp->next!=NULL){
        temp=temp->next;
    }
    temp->next=newNode;
}

int search(struct Node* head,int item){
    if(head==NULL) return 0;
    struct Node* temp=head;
    while(temp!=NULL){
        if(temp->data==item) return 1;
        temp=temp->next;
    }
    return 0;
}

void deleteStart(struct Node* head){
    struct Node* temp=head->next;
    head->next=NULL;
    head=temp;


}



int main(){

}