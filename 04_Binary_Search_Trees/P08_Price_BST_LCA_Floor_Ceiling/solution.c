/* P08 - Price BST: LCA, Floor, Ceiling, Range Sum  (Topic: Binary Search Trees, Data structure: BST)
 * Commands: LCA a b | FLOOR x | CEIL x | RANGESUM lo hi */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node { int key; struct Node *l, *r; } Node;

static Node *insert(Node *p, int key) {
    if (!p) { p = malloc(sizeof(Node)); p->key = key; p->l = p->r = NULL; return p; }
    if (key < p->key) p->l = insert(p->l, key);
    else if (key > p->key) p->r = insert(p->r, key);
    return p;
}
static int present(Node *p, int key) {
    while (p && p->key != key) p = key < p->key ? p->l : p->r;
    return p != NULL;
}
static void rangeSum(Node *p, int lo, int hi, long *sum, int *cnt) {
    if (!p) return;
    if (p->key > lo) rangeSum(p->l, lo, hi, sum, cnt);          /* prune left when p->key <= lo */
    if (p->key >= lo && p->key <= hi) { *sum += p->key; (*cnt)++; }
    if (p->key < hi) rangeSum(p->r, lo, hi, sum, cnt);          /* prune right when p->key >= hi */
}
static void freeTree(Node *p) { if (p) { freeTree(p->l); freeTree(p->r); free(p); } }

int main(void) {
    int n, x, a, b;
    Node *root = NULL;
    char cmd[16];
    if (scanf("%d", &n) != 1 || n < 1) { printf("Invalid input\n"); return 1; }
    for (int i = 0; i < n; i++) { if (scanf("%d", &x) != 1) return 1; root = insert(root, x); }
    int q;
    if (scanf("%d", &q) != 1) q = 0;
    while (q-- > 0 && scanf("%15s", cmd) == 1) {
        if (!strcmp(cmd, "LCA")) {
            scanf("%d %d", &a, &b);
            if (!present(root, a) || !present(root, b)) {
                printf("LCA %d %d: %d not present in the tree\n", a, b, present(root, a) ? b : a);
                continue;
            }
            Node *p = root;
            while (p) {                                     /* walk down until the keys split */
                if (a < p->key && b < p->key) p = p->l;
                else if (a > p->key && b > p->key) p = p->r;
                else break;
            }
            printf("LCA %d %d: %d\n", a, b, p->key);
        } else if (!strcmp(cmd, "FLOOR") || !strcmp(cmd, "CEIL")) {
            scanf("%d", &x);
            int isFloor = cmd[0] == 'F', has = 0, best = 0;
            for (Node *p = root; p; ) {
                if (p->key == x) { best = x; has = 1; break; }
                if (isFloor) { if (p->key < x) { best = p->key; has = 1; p = p->r; } else p = p->l; }
                else         { if (p->key > x) { best = p->key; has = 1; p = p->l; } else p = p->r; }
            }
            if (has) printf("%s %d: %d\n", cmd, x, best);
            else printf("%s %d: none\n", cmd, x);
        } else if (!strcmp(cmd, "RANGESUM")) {
            long sum = 0; int cnt = 0;
            scanf("%d %d", &a, &b);
            rangeSum(root, a, b, &sum, &cnt);
            printf("RANGESUM %d %d: sum = %ld (%d prices)\n", a, b, sum, cnt);
        } else printf("Unknown command %s\n", cmd);
    }
    freeTree(root);
    return 0;
}
