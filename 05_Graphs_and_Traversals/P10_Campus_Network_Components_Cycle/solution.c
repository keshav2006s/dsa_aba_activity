/* P10 - Campus Network Components and Cycle  (Topic: Graphs and Traversals, Data structure: Adjacency list, DFS)
 * Counts connected components and reports one cycle if the network contains any. */
#include <stdio.h>
#include <stdlib.h>

#define MAXV 50

typedef struct Adj { int v; struct Adj *next; } Adj;

static Adj *head[MAXV + 1], *tail[MAXV + 1];
static int vis[MAXV + 1], parent[MAXV + 1], n;
static int cycFound = 0, cu = 0, cv = 0;

static int hasEdge(int a, int b) { for (Adj *p = head[a]; p; p = p->next) if (p->v == b) return 1; return 0; }
static void append(int a, int b) {
    Adj *x = malloc(sizeof(Adj)); x->v = b; x->next = NULL;
    if (tail[a]) tail[a]->next = x; else head[a] = x;
    tail[a] = x;
}

static void dfs(int u) {
    vis[u] = 1;
    printf(" %d", u);
    for (Adj *p = head[u]; p; p = p->next) {
        int v = p->v;
        if (!vis[v]) { parent[v] = u; dfs(v); }
        else if (v != parent[u] && !cycFound) { cycFound = 1; cu = u; cv = v; }   /* back edge */
    }
}

int main(void) {
    int m;
    if (scanf("%d %d", &n, &m) != 2 || n < 1 || n > MAXV) { printf("Invalid input\n"); return 1; }
    for (int i = 0; i < m; i++) {
        int a, b;
        if (scanf("%d %d", &a, &b) != 2 || a < 1 || b < 1 || a > n || b > n) { printf("Invalid edge\n"); return 1; }
        if (a == b || hasEdge(a, b)) { printf("Edge %d-%d ignored (self-loop or duplicate)\n", a, b); continue; }
        append(a, b); append(b, a);
    }

    int comps = 0;
    printf("Connected components (DFS order):\n");
    for (int s = 1; s <= n; s++) {
        if (vis[s]) continue;
        comps++;
        parent[s] = 0;
        printf("  Component %d:", comps);
        dfs(s);
        printf("\n");
    }
    printf("Number of connected components: %d\n", comps);

    if (cycFound) {
        int list[MAXV + 1], k = 0, x = cu;
        list[k++] = x;
        while (x != cv) { x = parent[x]; list[k++] = x; }
        printf("Cycle detected: ");
        for (int i = 0; i < k; i++) printf("%d -> ", list[i]);
        printf("%d\n", list[0]);
    } else printf("Cycle detected: NO (the network is a forest)\n");

    for (int i = 1; i <= n; i++) { Adj *p = head[i]; while (p) { Adj *nx = p->next; free(p); p = nx; } }
    return 0;
}
