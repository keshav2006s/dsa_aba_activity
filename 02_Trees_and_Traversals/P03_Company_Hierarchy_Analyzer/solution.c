/* P03 - Company Hierarchy Analyzer  (Topic: Trees and Traversals, Data structure: Binary tree)
 * Each manager has at most two direct reports (left and right child). */
#include <stdio.h>
#include <string.h>

#define MAXN 50

typedef struct { int id; char name[24]; int l, r; } Emp;   /* l, r are array indexes, -1 = none */

static Emp e[MAXN];
static int n;
static int pathBuf[MAXN];

static int findId(int id) { for (int i = 0; i < n; i++) if (e[i].id == id) return i; return -1; }

static void pre(int i)  { if (i < 0) return; printf("%s(%d) ", e[i].name, e[i].id); pre(e[i].l); pre(e[i].r); }
static void in(int i)   { if (i < 0) return; in(e[i].l); printf("%s(%d) ", e[i].name, e[i].id); in(e[i].r); }
static void post(int i) { if (i < 0) return; post(e[i].l); post(e[i].r); printf("%s(%d) ", e[i].name, e[i].id); }

static int findPath(int i, int target, int depth) {          /* returns path length or 0 */
    if (i < 0) return 0;
    pathBuf[depth] = i;
    if (e[i].id == target) return depth + 1;
    int d = findPath(e[i].l, target, depth + 1);
    if (d) return d;
    return findPath(e[i].r, target, depth + 1);
}

int main(void) {
    int lid[MAXN], rid[MAXN];
    if (scanf("%d", &n) != 1 || n < 1 || n > MAXN) { printf("Invalid input\n"); return 1; }
    for (int i = 0; i < n; i++)
        if (scanf("%d %23s %d %d", &e[i].id, e[i].name, &lid[i], &rid[i]) != 4) { printf("Invalid input\n"); return 1; }
    for (int i = 0; i < n; i++) {
        e[i].l = lid[i] ? findId(lid[i]) : -1;
        e[i].r = rid[i] ? findId(rid[i]) : -1;
    }
    int query;
    if (scanf("%d", &query) != 1) query = -1;

    printf("Preorder   : "); pre(0);  printf("\n");
    printf("Inorder    : "); in(0);   printf("\n");
    printf("Postorder  : "); post(0); printf("\n");

    /* level order with a queue; lev[] stores the level of each employee */
    int q[MAXN], lev[MAXN], f = 0, r = 0, maxLev = 0;
    q[r++] = 0; lev[0] = 0;
    printf("Level order:\n");
    int curLev = -1;
    while (f < r) {
        int u = q[f++];
        if (lev[u] != curLev) {
            if (curLev != -1) printf("\n");
            curLev = lev[u];
            printf("  Level %d: ", curLev);
        }
        printf("%s ", e[u].name);
        if (lev[u] > maxLev) maxLev = lev[u];
        if (e[u].l >= 0) { lev[e[u].l] = lev[u] + 1; q[r++] = e[u].l; }
        if (e[u].r >= 0) { lev[e[u].r] = lev[u] + 1; q[r++] = e[u].r; }
    }
    printf("\n");

    int leaves = 0, single = 0;
    printf("Employees without reports:");
    for (int i = 0; i < n; i++) {
        if (e[i].l < 0 && e[i].r < 0) { leaves++; printf(" %s", e[i].name); }
        else if (e[i].l < 0 || e[i].r < 0) single++;
    }
    printf("\n");
    printf("Total employees          : %d\n", n);
    printf("Hierarchy height (levels): %d\n", maxLev + 1);
    printf("Leaf employees           : %d\n", leaves);
    printf("Managers with 1 report   : %d\n", single);

    int len = findPath(0, query, 0);
    if (len) {
        printf("Chain of command for %d  : ", query);
        for (int i = 0; i < len; i++) printf("%s%s", e[pathBuf[i]].name, i < len - 1 ? " -> " : "\n");
    } else printf("Chain of command for %d  : employee not found\n", query);
    return 0;
}
