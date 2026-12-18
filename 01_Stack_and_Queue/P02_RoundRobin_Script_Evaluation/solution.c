/* P02 - Round-Robin Answer-Script Evaluation  (Topic: Stack and Queue, Data structure: Circular queue)
 * An evaluator spends at most one time slice on a script, then the unfinished
 * script goes to the back of the circular queue. */
#include <stdio.h>

#define MAXN 50

typedef struct { int id, burst, remain, finish; } Script;

static Script s[MAXN];
static int queue[MAXN], front = 0, count = 0, n;

static void enqueue(int i) { queue[(front + count) % n] = i; count++; }
static int dequeue(void)   { int i = queue[front]; front = (front + 1) % n; count--; return i; }

int main(void) {
    int q;
    if (scanf("%d %d", &n, &q) != 2 || n < 1 || n > MAXN || q < 1) { printf("Invalid input\n"); return 1; }
    for (int i = 0; i < n; i++) {
        if (scanf("%d %d", &s[i].id, &s[i].burst) != 2 || s[i].burst < 1) { printf("Invalid input\n"); return 1; }
        s[i].remain = s[i].burst;
        enqueue(i);
    }

    printf("Evaluation timeline (time slice = %d minutes)\n", q);
    int t = 0, slices = 0;
    while (count > 0) {
        int i = dequeue();
        int run = s[i].remain < q ? s[i].remain : q;
        s[i].remain -= run;
        slices++;
        printf("t=%3d-%3d  Script %d evaluated for %d min", t, t + run, s[i].id, run);
        t += run;
        if (s[i].remain == 0) { s[i].finish = t; printf("  -> COMPLETED\n"); }
        else { printf("  (remaining %d)\n", s[i].remain); enqueue(i); }
    }

    /* selection sort of the scripts by completion time (ties: smaller id first) */
    int order[MAXN];
    for (int i = 0; i < n; i++) order[i] = i;
    for (int i = 0; i < n - 1; i++) {
        int m = i;
        for (int j = i + 1; j < n; j++) {
            Script *a = &s[order[j]], *b = &s[order[m]];
            if (a->finish < b->finish || (a->finish == b->finish && a->id < b->id)) m = j;
        }
        int tmp = order[i]; order[i] = order[m]; order[m] = tmp;
    }

    printf("\nCompletion order\n");
    printf("%-5s %-8s %-6s %-11s %s\n", "Rank", "Script", "Burst", "Completion", "Waiting");
    double sumT = 0, sumW = 0;
    for (int i = 0; i < n; i++) {
        Script *p = &s[order[i]];
        int wait = p->finish - p->burst;
        printf("%-5d %-8d %-6d %-11d %d\n", i + 1, p->id, p->burst, p->finish, wait);
        sumT += p->finish; sumW += wait;
    }
    printf("\nTotal slices used : %d\n", slices);
    printf("Average turnaround: %.2f minutes\n", sumT / n);
    printf("Average waiting   : %.2f minutes\n", sumW / n);
    return 0;
}
