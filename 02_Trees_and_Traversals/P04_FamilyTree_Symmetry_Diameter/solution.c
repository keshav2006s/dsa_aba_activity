/* P04 - Family-Tree Symmetry, Diameter and Level Sums  (Topic: Trees and Traversals, Data structure: Binary tree)
 * Input lines: value leftIndex rightIndex  (1-based line numbers, 0 = no child). Line 1 is the root. */
#include <stdio.h>

#define MAXN 50

static int val[MAXN], L[MAXN], R[MAXN], n;
static int diameter = 0;

static int max2(int a, int b) { return a > b ? a : b; }

/* height in edges; an empty tree has height -1. Also updates the diameter. */
static int height(int i) {
    if (i < 0) return -1;
    int lh = height(L[i]), rh = height(R[i]);
    if (lh + rh + 2 > diameter) diameter = lh + rh + 2;
    return 1 + max2(lh, rh);
}

static int mirror(int a, int b) {
    if (a < 0 && b < 0) return 1;
    if (a < 0 || b < 0) return 0;
    return val[a] == val[b] && mirror(L[a], R[b]) && mirror(R[a], L[b]);
}

int main(void) {
    if (scanf("%d", &n) != 1 || n < 1 || n > MAXN) { printf("Invalid input\n"); return 1; }
    for (int i = 0; i < n; i++) {
        int l, r;
        if (scanf("%d %d %d", &val[i], &l, &r) != 3) { printf("Invalid input\n"); return 1; }
        L[i] = l - 1; R[i] = r - 1;               /* 0 becomes -1 (no child) */
    }

    int h = height(0);
    int sym = mirror(L[0], R[0]);

    /* level sums by BFS */
    int q[MAXN], lev[MAXN], f = 0, r = 0, sum[MAXN] = {0}, levels = 0;
    q[r++] = 0; lev[0] = 0;
    while (f < r) {
        int u = q[f++];
        sum[lev[u]] += val[u];
        if (lev[u] + 1 > levels) levels = lev[u] + 1;
        if (L[u] >= 0) { lev[L[u]] = lev[u] + 1; q[r++] = L[u]; }
        if (R[u] >= 0) { lev[R[u]] = lev[u] + 1; q[r++] = R[u]; }
    }

    int leaves = 0;
    for (int i = 0; i < n; i++) if (L[i] < 0 && R[i] < 0) leaves++;

    printf("Nodes (family members) : %d\n", n);
    printf("Leaf nodes             : %d\n", leaves);
    printf("Height (edges)         : %d\n", h);
    printf("Mirror symmetric       : %s\n", sym ? "YES" : "NO");
    printf("Diameter (edges)       : %d\n", diameter);
    printf("Level sums:\n");
    int best = 0;
    for (int i = 0; i < levels; i++) {
        printf("  Level %d: %d\n", i, sum[i]);
        if (sum[i] > sum[best]) best = i;
    }
    printf("Level with maximum sum : %d (sum = %d)\n", best, sum[best]);
    return 0;
}
