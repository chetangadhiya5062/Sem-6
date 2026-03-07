#include<stdio.h>
#include<stdlib.h>
#include<math.h>

#define MAX 3

typedef struct Node{
    int cost;
    int node;
    int *path;
    int p_length;
    struct Node *next;
} Node;

typedef struct Edge{
    int dest;
    int weight;
    struct Edge *next;
} Edge;

typedef struct{
    Edge *head;
} AdjList;

typedef struct {
    int size;
    AdjList *array;
} Graph;

Node *newNode(int cost,int node,int p_length,int *path){
    Node *temp = (Node *)malloc(sizeof(Node));
    temp->cost = cost;
    temp->node = node;
    temp->p_length = p_length;
    temp->path = (int *)malloc(p_length * sizeof(int));

    for(int i = 0;i<p_length;i++){
        temp->path[i] = path[i];
    }
    temp->next = NULL;
    return temp;
}

void push(Node **head,int cost,int node,int *path,int p_length){
    Node *temp = newNode(cost,node,path,p_length);
    if(*head == NULL || (*head)->cost > cost ){
        temp->next = *head;
        *head = temp;
    }
    else{
        Node *curr = *head;
        while(curr->next && curr->next->cost <+ cost){
            curr = curr->next;
        }
        temp->next = curr->next;
        curr->next = temp;
    }
}

Node *pop(Node **head){
    if(*head == NULL){
        return NULL;
    }
    Node *temp = *head;
    *head = (*head)->next;
    return temp;
}