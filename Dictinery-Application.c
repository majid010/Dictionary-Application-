#include <stdio.h>

#define MAX 100

struct Process {
    int pid;
    int bt;
    int rem;
};

struct CircularQueue {
    int q[MAX];
    int front, rear, count, size;
};

void init(struct CircularQueue *cq, int size) {
    cq->front = 0;
    cq->rear = 0;
    cq->count = 0;
    cq->size = size;
}

void enqueue(struct CircularQueue *cq, int item) {
    cq->q[cq->rear] = item;
    cq->rear = (cq->rear + 1) % cq->size;
    cq->count++;
}

int dequeue(struct CircularQueue *cq) {
    int item = cq->q[cq->front];
    cq->front = (cq->front + 1) % cq->size;
    cq->count--;
    return item;
}

void roundRobin(struct Process p[], int n, int quantum) {
    struct CircularQueue cq;
    int time = 0;

    init(&cq, n);

    for (int i = 0; i < n; i++)
        enqueue(&cq, i);

    printf("\nExecution Order:\n");

    while (cq.count > 0) {
        int i = dequeue(&cq);

        if (p[i].rem > quantum) {
            printf("P%d (%d-%d)\n",
                   p[i].pid, time, time + quantum);

            time += quantum;
            p[i].rem -= quantum;
            enqueue(&cq, i);
        } else {
            printf("P%d (%d-%d)\n",
                   p[i].pid, time, time + p[i].rem);

            time += p[i].rem;
            p[i].rem = 0;
        }
    }

    printf("\nTotal CPU Time = %d\n", time);
}

int main() {
    struct Process p[MAX];
    int n, quantum = 2;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;

        printf("Enter burst time for P%d: ", i + 1);
        scanf("%d", &p[i].bt);

        p[i].rem = p[i].bt;
    }

    roundRobin(p, n, quantum);

    return 0;
}