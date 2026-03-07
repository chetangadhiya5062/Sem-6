#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int jug1, jug2;
    char action[50];
} State;

typedef struct {
    State *queue;
    int front, rear, capacity;
} Queue;

void initQueue(Queue *q, int size) {
    q->queue = (State *)malloc(size * sizeof(State));
    q->front = q->rear = 0;
    q->capacity = size;
}

int isEmpty(Queue *q) {
    return q->front == q->rear;
}

void enqueue(Queue *q, State s) {
    if (q->rear < q->capacity) {
        q->queue[q->rear++] = s;
    }
}

State dequeue(Queue *q) {
    return q->queue[q->front++];
}

void freeQueue(Queue *q) {
    free(q->queue);
}

int gcd(int a, int b) {
    return (b == 0) ? a : gcd(b, a % b);
}

void solutionPath(State **parent, int x, int y) {
    if (x == 0 && y == 0) {
        printf("(%d, %d) -> Start at (0,0)\n", x, y);
        return;
    }

    State prev = parent[x][y];
    solutionPath(parent, prev.jug1, prev.jug2);
    printf("(%d, %d) -> %s\n", x, y, prev.action);
}

void bfsWaterJug(int jc1, int jc2, int t1, int t2) {
    if ((t1 % gcd(jc1, jc2) != 0) || (t2 % gcd(jc1, jc2) != 0) || (t1 > jc1) || (t2 > jc2)) {
        printf("No solution possible.\n");
        return;
    }

    int **visited = (int **)malloc((jc1 + 1) * sizeof(int *));
    State **parent = (State **)malloc((jc1 + 1) * sizeof(State *));
    for (int i = 0; i <= jc1; i++) {
        visited[i] = (int *)calloc(jc2 + 1, sizeof(int));
        parent[i] = (State *)malloc((jc2 + 1) * sizeof(State));
    }


    Queue q;
    initQueue(&q, (jc1 + 1) * (jc2 + 1));

    enqueue(&q, (State){0, 0, "Start at (0,0)"});
    visited[0][0] = 1;

    printf("Traversal Path:\n");

    while (!isEmpty(&q)) {
        State current = dequeue(&q);
        int x = current.jug1, y = current.jug2;

        printf("(%d, %d) -> %s\n", x, y, current.action);

        if (x == t1 && y == t2) {
            printf("\nSolution Found!\n\nSolution Path:\n");
            solutionPath(parent, x, y);
            break;
        }

        State newState;
        
        if (!visited[jc1][y]) {
            visited[jc1][y] = 1;
            parent[jc1][y] = (State){x, y, "Filled Jug 1"};
            enqueue(&q, (State){jc1, y, "Filled Jug 1"});
        }

        if (!visited[x][jc2]) {
            visited[x][jc2] = 1;
            parent[x][jc2] = (State){x, y, "Filled Jug 2"};
            enqueue(&q, (State){x, jc2, "Filled Jug 2"});
        }

        if (!visited[0][y]) {
            visited[0][y] = 1;
            parent[0][y] = (State){x, y, "Emptied Jug 1"};
            enqueue(&q, (State){0, y, "Emptied Jug 1"});
        }

        if (!visited[x][0]) {
            visited[x][0] = 1;
            parent[x][0] = (State){x, y, "Emptied Jug 2"};
            enqueue(&q, (State){x, 0, "Emptied Jug 2"});
        }

        int pour = (x + y > jc2) ? jc2 - y : x;
        if (!visited[x - pour][y + pour]) {
            visited[x - pour][y + pour] = 1;
            parent[x - pour][y + pour] = (State){x, y, "Poured from Jug 1 to Jug 2"};
            enqueue(&q, (State){x - pour, y + pour, "Poured from Jug 1 to Jug 2"});
        }

        pour = (x + y > jc1) ? jc1 - x : y;
        if (!visited[x + pour][y - pour]) {
            visited[x + pour][y - pour] = 1;
            parent[x + pour][y - pour] = (State){x, y, "Poured from Jug 2 to Jug 1"};
            enqueue(&q, (State){x + pour, y - pour, "Poured from Jug 2 to Jug 1"});
        }
    }

    freeQueue(&q);
    for (int i = 0; i <= jc1; i++) {
        free(visited[i]);
        free(parent[i]);
    }
    free(visited);
    free(parent);
}

int main() {
    int jc1, jc2, t1, t2;

    printf("Enter the capacity of Jug 1: ");
    scanf("%d", &jc1);

    printf("Enter the capacity of Jug 2: ");
    scanf("%d", &jc2);

    printf("Enter the target amount in Jug 1: ");
    scanf("%d", &t1);

    printf("Enter the target amount in Jug 2: ");
    scanf("%d", &t2);

    printf("\nSteps to reach (%d, %d):\n", t1, t2);
    bfsWaterJug(jc1, jc2, t1, t2);

    return 0;
}
