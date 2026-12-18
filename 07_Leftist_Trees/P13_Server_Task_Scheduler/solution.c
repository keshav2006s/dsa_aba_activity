/* P13 - Server Task Scheduler  (Topic: Leftist Trees, Data structure: Leftist min-heap)
 * Lower priority number = more urgent. Equal priorities run in arrival order.
 * Commands: ADD name priority | RUN | PEEK | SIZE | SHOW */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char name[24];
    int pri, seq, npl;                 /* npl = null path length (npl of NULL is -1) */
    struct Node *l, *r;
} Node;

static int npl(Node *p) { return p ? p->npl : -1; }
static int before(Node *a, Node *b) { return a->pri < b->pri || (a->pri == b->pri && a->seq < b->seq); }

static Node *merge(Node *a, Node *b) {
    if (!a) return b;
    if (!b) return a;
    if (before(b, a)) { Node *t = a; a = b; b = t; }     /* a holds the smaller root */
    a->r = merge(a->r, b);                                /* merge along the right path */
    if (npl(a->l) < npl(a->r)) { Node *t = a->l; a->l = a->r; a->r = t; }   /* keep it leftist */
    a->npl = npl(a->r) + 1;
    return a;
}

static void show(Node *p, const char *tag, int depth) {
    if (!p) return;
    printf("%*s%s%s [priority=%d, npl=%d]\n", depth * 4, "", tag, p->name, p->pri, p->npl);
    show(p->l, "L:", depth + 1);
    show(p->r, "R:", depth + 1);
}
static void freeTree(Node *p) { if (p) { freeTree(p->l); freeTree(p->r); free(p); } }

int main(void) {
    Node *heap = NULL;
    int size = 0, seq = 0;
    char cmd[16];
    while (scanf("%15s", cmd) == 1) {
        if (!strcmp(cmd, "ADD")) {
            Node *n = malloc(sizeof(Node));
            if (scanf("%23s %d", n->name, &n->pri) != 2) { free(n); break; }
            n->seq = ++seq; n->npl = 0; n->l = n->r = NULL;
            heap = merge(heap, n); size++;
            printf("ADD %s: queued with priority %d\n", n->name, n->pri);
        } else if (!strcmp(cmd, "RUN")) {
            if (!heap) { printf("RUN: no pending tasks\n"); continue; }
            Node *top = heap;
            printf("RUN: executing %s (priority %d)\n", top->name, top->pri);
            heap = merge(top->l, top->r); size--;
            free(top);
        } else if (!strcmp(cmd, "PEEK")) {
            if (heap) printf("PEEK: next task is %s (priority %d)\n", heap->name, heap->pri);
            else printf("PEEK: no pending tasks\n");
        } else if (!strcmp(cmd, "SIZE")) printf("SIZE: %d pending task(s)\n", size);
        else if (!strcmp(cmd, "SHOW")) {
            if (!heap) printf("SHOW: heap is empty\n");
            else { printf("SHOW: leftist heap (preorder)\n"); show(heap, "", 1); }
        } else printf("Unknown command %s\n", cmd);
    }
    freeTree(heap);
    return 0;
}
