#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX 100

typedef struct
{
    int items[MAX];
    int front, rear;
} Queue;

void initQueue(Queue *q)
{
    q->front = -1;
    q->rear = -1;
}

bool isEmptyQueue(Queue *q)
{
    return q->front == -1;
}

void enqueue(Queue *q, int value)
{
    if (q->rear == MAX - 1)
        return;
    if (q->front == -1)
        q->front = 0;
    q->items[++q->rear] = value;
}

int dequeue(Queue *q)
{
    if (isEmptyQueue(q))
        return -1;
    int item = q->items[q->front];
    if (q->front >= q->rear)
        q->front = q->rear = -1;
    else
        q->front++;
    return item;
}

typedef struct
{
    int items[MAX];
    int top;
} Stack;

void initStack(Stack *s)
{
    s->top = -1;
}

bool isEmptyStack(Stack *s)
{
    return s->top == -1;
}

void push(Stack *s, int value)
{
    if (s->top == MAX - 1)
        return;
    s->items[++s->top] = value;
}

int pop(Stack *s)
{
    if (isEmptyStack(s))
        return -1;
    return s->items[s->top--];
}

void bfs(int tree[MAX][MAX], int root, int n, int target)
{
    Queue q;
    initQueue(&q);
    bool visited[MAX] = {false};
    int distance[MAX] = {0};

    enqueue(&q, root);
    visited[root] = true;

    printf("BFS Traversal: ");
    while (!isEmptyQueue(&q))
    {
        int curr = dequeue(&q);
        printf("%d ", curr);

        if (curr == target)
        {
            printf("\nDistance from %d to %d using BFS: %d\n", root, target, distance[curr]);
            return;
        }

        for (int i = 0; i < n; i++)
        {
            if (tree[curr][i] == 1 && !visited[i])
            {
                enqueue(&q, i);
                visited[i] = true;
                distance[i] = distance[curr] + 1;
            }
        }
    }
    printf("\nTarget node %d not found.\n", target);
}

void dfs(int tree[MAX][MAX], int root, int n, int target, int depth)
{
    Stack st;
    initStack(&st);
    bool visited[MAX] = {false};
    int distance[MAX] = {0};

    push(&st, root);
    visited[root] = true;

    printf("DFS Traversal: ");
    while (!isEmptyStack(&st))
    {
        int curr = pop(&st);
        printf("%d ", curr);

        if (curr == target)
        {
            printf("\nDistance from %d to %d using DFS: %d\n", root, target, distance[curr]);
            return;
        }

        for (int i = n - 1; i >= 0; i--)
        {
            if (tree[curr][i] == 1 && !visited[i])
            {
                push(&st, i);
                visited[i] = true;
                distance[i] = distance[curr] + 1;
            }
        }
    }
    printf("\nTarget node %d not found.\n", target);
}

int main()
{
    int n, edges;
    printf("Enter the number of nodes: ");
    scanf("%d", &n);

    int tree[MAX][MAX] = {0};

    printf("Enter the number of edges: ");
    scanf("%d", &edges);

    printf("Enter the edges (parent child):\n");
    for (int i = 0; i < edges; i++)
    {
        int parent, child;
        scanf("%d %d", &parent, &child);
        tree[parent][child] = 1;
        tree[child][parent] = 1;
    }

    int root, target;
    printf("Enter Root Node: ");
    scanf("%d", &root);
    printf("Enter Target Node: ");
    scanf("%d", &target);

    if (root >= 0 && root < n && target >= 0 && target < n)
    {
        printf("\n");
        bfs(tree, root, n, target);
        printf("\n");
        dfs(tree, root, n, target, 0);
    }
    else
    {
        printf("Nodes must be in the range [0, %d].\n", n - 1);
    }

    return 0;
}
