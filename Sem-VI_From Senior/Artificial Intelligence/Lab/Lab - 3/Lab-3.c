#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define MAX_NODES 100

typedef struct PQNode {
    int cost;
    int node;
    int *path;
    int path_len;
    struct PQNode *next;
} PQNode;

PQNode *newPQNode(int cost, int node, int *path, int path_len) {
    PQNode *temp = (PQNode *)malloc(sizeof(PQNode));
    temp->cost = cost;
    temp->node = node;
    temp->path_len = path_len;
    temp->path = (int *)malloc(path_len * sizeof(int));
    for (int i = 0; i < path_len; i++)
        temp->path[i] = path[i];
    temp->next = NULL;
    return temp;
}

void push(PQNode **head, int cost, int node, int *path, int path_len) {
    PQNode *temp = newPQNode(cost, node, path, path_len);
    if (*head == NULL || (*head)->cost > cost) {
        temp->next = *head;
        *head = temp;
    } else {
        PQNode *curr = *head;
        while (curr->next && curr->next->cost <= cost)
            curr = curr->next;
        temp->next = curr->next;
        curr->next = temp;
    }
}

PQNode *pop(PQNode **head) {
    if (*head == NULL) return NULL;
    PQNode *temp = *head;
    *head = (*head)->next;
    return temp;
}

typedef struct Edge {
    int dest;
    int weight;
    struct Edge *next;
} Edge;

typedef struct {
    Edge *head;
} AdjList;

typedef struct {
    int size;
    AdjList *array;
} Graph;

Graph *createGraph(int size) {
    Graph *graph = (Graph *)malloc(sizeof(Graph));
    graph->size = size;
    graph->array = (AdjList *)malloc(size * sizeof(AdjList));
    for (int i = 0; i < size; i++)
        graph->array[i].head = NULL;
    return graph;
}

void addEdge(Graph *graph, int src, int dest, int weight) {
    Edge *newEdge = (Edge *)malloc(sizeof(Edge));
    newEdge->dest = dest;
    newEdge->weight = weight;
    newEdge->next = graph->array[src].head;
    graph->array[src].head = newEdge;
}

void uniformCostSearch(Graph *graph, int start, int goal) {
    PQNode *pq = NULL;
    int visited[MAX_NODES] = {0};
    int path[MAX_NODES];
    
    push(&pq, 0, start, path, 0);
    
    while (pq) {
        PQNode *current = pop(&pq);
        int cost = current->cost;
        int node = current->node;
        
        if (visited[node]) {
            free(current->path);
            free(current);
            continue;
        }
        
        visited[node] = 1;
        int path_len = current->path_len;
        int *new_path = (int *)malloc((path_len + 1) * sizeof(int));
        for (int i = 0; i < path_len; i++)
            new_path[i] = current->path[i];
        new_path[path_len] = node;
        path_len++;
        
        if (node == goal) {
            printf("Optimal Path: ");
            for (int i = 0; i < path_len; i++)
                printf("%d ", new_path[i]);
            printf("\nTotal Cost: %d\n", cost);
            free(new_path);
            free(current->path);
            free(current);
            return;
        }
        
        Edge *edge = graph->array[node].head;
        while (edge) {
            if (!visited[edge->dest])
                push(&pq, cost + edge->weight, edge->dest, new_path, path_len);
            edge = edge->next;
        }
        
        free(new_path);
        free(current->path);
        free(current);
    }
    printf("No path found!\n");
}

int main() {
    int nodes, edges;
    printf("Enter number of nodes and edges: ");
    scanf("%d %d", &nodes, &edges);
    
    Graph *graph = createGraph(nodes);
    printf("Enter edges (src dest weight):\n");
    for (int i = 0; i < edges; i++) {
        int src, dest, weight;
        scanf("%d %d %d", &src, &dest, &weight);
        addEdge(graph, src, dest, weight);
    }
    
    int start, goal;
    printf("Enter start and goal nodes: ");
    scanf("%d %d", &start, &goal);
    
    uniformCostSearch(graph, start, goal);
    
    return 0;
}
