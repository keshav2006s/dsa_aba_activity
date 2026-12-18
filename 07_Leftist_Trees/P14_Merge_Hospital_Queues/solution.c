/* P14 - Merging Two Hospitals' Queues  (Topic: Leftist Trees, Data structure: Leftist trees)
 * Input: n m, then n patients of hospital A, then m patients of hospital B (name severity).
 * Severity 1 = most critical. Ties: hospital A first, then arrival order (seq). */
#include <stdio.h>
#include <stdlib.h>

#define MAXP 50

typedef struct Node {
    char name[24], hosp;
    int sev, seq, npl;
    struct Node *l, *r;
} Node;

static int npl(Node *p) { return p ? p->npl : -1; }
static int before(Node *a, Node *b) { return a->sev < b->sev || (a->sev == b->sev && a->seq < b->seq); }

static Node *merge(Node *a, Node *b) {
    if (!a) return b;
    if (!b) return a;
    if (before(b, a)) { Node *t = a; a = b; b = t; }
    a->r = merge(a->r, b);
    if (npl(a->l) < npl(a->r)) { Node *t = a->l; a->l = a->r; a->r = t; }
    a->npl = npl(a->r) + 1;
    return a;
}

/* linear-time build: put every patient in a queue as a one-node heap, merge pairs until one is left */
static Node *build(Node **items, int cnt) {
    if (cnt == 0) return NULL;
    Node *q[2 * MAXP + 2];
    int h = 0, t = 0;
    for (int i = 0; i < cnt; i++) q[t++] = items[i];
    while (t - h > 1) { Node *a = q[h++], *b = q[h++]; q[t++] = merge(a, b); }
    return q[h];
}

static Node *readHospital(int cnt, char hosp, int *seq) {
    Node *items[MAXP];
    for (int i = 0; i < cnt; i++) {
        Node *p = malloc(sizeof(Node));
        if (scanf("%23s %d", p->name, &p->sev) != 2) { printf("Invalid input\n"); exit(1); }
        p->hosp = hosp; p->seq = ++(*seq); p->npl = 0; p->l = p->r = NULL;
        items[i] = p;
    }
    return build(items, cnt);
}

int main(void) {
    int n, m, seq = 0;
    if (scanf("%d %d", &n, &m) != 2 || n < 0 || m < 0 || n > MAXP || m > MAXP) { printf("Invalid input\n"); return 1; }
    Node *A = readHospital(n, 'A', &seq);
    Node *B = readHospital(m, 'B', &seq);

    printf("Hospital A: %d patient(s)", n);
    if (A) printf(", most critical: %s (severity %d)", A->name, A->sev);
    printf("\nHospital B: %d patient(s)", m);
    if (B) printf(", most critical: %s (severity %d)", B->name, B->sev);
    printf("\n");

    Node *M = merge(A, B);                     /* one merge call joins the two queues */
    printf("\nMerged queue: %d patient(s)", n + m);
    if (M) printf(", most critical: %s (severity %d)", M->name, M->sev);
    printf("\n\nTreatment order\n");
    int rank = 1;
    while (M) {
        Node *top = M;
        printf("  %2d. %-10s severity %d  (hospital %c)\n", rank++, top->name, top->sev, top->hosp);
        M = merge(top->l, top->r);
        free(top);
    }
    if (rank == 1) printf("  (no patients)\n");
    return 0;
}
