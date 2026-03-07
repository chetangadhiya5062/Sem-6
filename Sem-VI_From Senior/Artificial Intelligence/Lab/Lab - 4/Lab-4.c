#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define N 3

typedef struct Node
{
    int puzzle[N][N];
    int x, y;
    int g, h;
    struct Node *parent;
} Node;

typedef struct Heap
{
    Node **arr;
    int size, capacity;
} Heap;

int goal[N][N] = {{1, 2, 3}, {8, 0, 4}, {7, 6, 5}};

int heuristic(int puzzle[N][N])
{
    int h = 0;
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            if (puzzle[i][j] != 0)
            {
                int val = puzzle[i][j] - 1;
                int goalX = val / N, goalY = val % N;
                h += abs(i - goalX) + abs(j - goalY);
            }
        }
    }
    return h;
}

Node *createNode(int puzzle[N][N], int x, int y, int newX, int newY, int g, Node *parent)
{
    Node *node = (Node *)malloc(sizeof(Node));
    memcpy(node->puzzle, puzzle, sizeof(node->puzzle));
    node->puzzle[x][y] = node->puzzle[newX][newY];
    node->puzzle[newX][newY] = 0;
    node->x = newX;
    node->y = newY;
    node->g = g;
    node->h = heuristic(node->puzzle);
    node->parent = parent;
    return node;
}

Heap *createHeap(int capacity)
{
    Heap *heap = (Heap *)malloc(sizeof(Heap));
    heap->arr = (Node **)malloc(sizeof(Node *) * capacity);
    heap->size = 0;
    heap->capacity = capacity;
    return heap;
}

void insertHeap(Heap *heap, Node *node)
{
    int i = heap->size++;
    while (i && (heap->arr[(i - 1) / 2]->g + heap->arr[(i - 1) / 2]->h) > (node->g + node->h))
    {
        heap->arr[i] = heap->arr[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    heap->arr[i] = node;
}

Node *extractMin(Heap *heap)
{
    if (heap->size == 0)
        return NULL;
    Node *minNode = heap->arr[0];
    Node *lastNode = heap->arr[--heap->size];
    int i = 0;
    while (2 * i + 1 < heap->size)
    {
        int smallest = 2 * i + 1;
        if (smallest + 1 < heap->size && (heap->arr[smallest + 1]->g + heap->arr[smallest + 1]->h) < (heap->arr[smallest]->g + heap->arr[smallest]->h))
            smallest++;
        if ((lastNode->g + lastNode->h) <= (heap->arr[smallest]->g + heap->arr[smallest]->h))
            break;
        heap->arr[i] = heap->arr[smallest];
        i = smallest;
    }
    heap->arr[i] = lastNode;
    return minNode;
}

int calculateSteps(Node *node)
{
    int steps = 0;
    while (node->parent != NULL)
    {
        steps++;
        node = node->parent;
    }
    return steps;
}

void printPuzzle(int puzzle[N][N], int step)
{
    printf("Step %d:\n", step);
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
            printf("%d ", puzzle[i][j]);
        printf("\n");
    }
    printf("\n");
}

void printSolution(Node *node)
{
    if (node == NULL)
        return;
    printSolution(node->parent);
    static int step = 0;
    printPuzzle(node->puzzle, step++);
}

void solve(int puzzle[N][N])
{
    Heap *openSet = createHeap(1000);
    int x, y;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            if (puzzle[i][j] == 0)
            {
                x = i;
                y = j;
            }

    Node *root = createNode(puzzle, x, y, x, y, 0, NULL);
    insertHeap(openSet, root);

    int row[] = {-1, 1, 0, 0};
    int col[] = {0, 0, -1, 1};

    while (openSet->size > 0)
    {
        Node *minNode = extractMin(openSet);
        if (memcmp(minNode->puzzle, goal, sizeof(goal)) == 0)
        {
            int steps = calculateSteps(minNode);
            printf("\nSolution found in %d steps:\n", steps);
            printSolution(minNode);
            return;
        }

        for (int i = 0; i < 4; i++)
        {
            int newX = minNode->x + row[i], newY = minNode->y + col[i];
            if (newX >= 0 && newX < N && newY >= 0 && newY < N)
                insertHeap(openSet, createNode(minNode->puzzle, minNode->x, minNode->y, newX, newY, minNode->g + 1, minNode));
        }
    }
    printf("No solution found!\n");
}

int main()
{
    int puzzle[N][N];
    printf("Enter the initial 3x3 puzzle configuration (use 0 for empty tile):\n");
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            scanf("%d", &puzzle[i][j]);
        }
    }
    solve(puzzle);
    return 0;
}
