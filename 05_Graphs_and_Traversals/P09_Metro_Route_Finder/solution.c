/* P09 - Metro Route Finder  (Topic: Graphs and Traversals, Data structure: Adjacency matrix, BFS)
 * BFS gives the route with the fewest hops between two stations. */
#include <stdio.h>
#include <string.h>

#define MAXS 20

static char name[MAXS][24];
static int adj[MAXS][MAXS], n;

static int idx(const char *s) { for (int i = 0; i < n; i++) if (!strcmp(name[i], s)) return i; return -1; }

static int bfs(int s, int d, int parent[]) {
    int vis[MAXS] = {0}, q[MAXS], f = 0, r = 0;
    for (int i = 0; i < n; i++) parent[i] = -1;
    vis[s] = 1; q[r++] = s;
    while (f < r) {
        int u = q[f++];
        if (u == d) return 1;
        for (int v = 0; v < n; v++)
            if (adj[u][v] && !vis[v]) { vis[v] = 1; parent[v] = u; q[r++] = v; }
    }
    return 0;
}
static int printPath(int d, int parent[]) {            /* prints route, returns number of hops */
    if (parent[d] == -1) { printf("%s", name[d]); return 0; }
    int h = printPath(parent[d], parent);
    printf(" -> %s", name[d]);
    return h + 1;
}

int main(void) {
    int m, q;
    char a[24], b[24];
    if (scanf("%d", &n) != 1 || n < 1 || n > MAXS) { printf("Invalid input\n"); return 1; }
    for (int i = 0; i < n; i++) scanf("%23s", name[i]);
    if (scanf("%d", &m) != 1) return 1;
    for (int i = 0; i < m; i++) {
        scanf("%23s %23s", a, b);
        int u = idx(a), v = idx(b);
        if (u < 0 || v < 0) { printf("Unknown station in line %s - %s ignored\n", a, b); continue; }
        adj[u][v] = adj[v][u] = 1;
    }

    printf("Adjacency matrix (%d stations)\n", n);
    for (int i = 0; i < n; i++) printf("  %2d = %s\n", i, name[i]);
    printf("     ");
    for (int j = 0; j < n; j++) printf("%2d ", j);
    printf("\n");
    for (int i = 0; i < n; i++) {
        printf("  %2d ", i);
        for (int j = 0; j < n; j++) printf("%2d ", adj[i][j]);
        printf("\n");
    }

    if (scanf("%d", &q) != 1) q = 0;
    for (int i = 1; i <= q; i++) {
        scanf("%23s %23s", a, b);
        int s = idx(a), d = idx(b), parent[MAXS];
        printf("\nTrip %d: %s to %s\n", i, a, b);
        if (s < 0 || d < 0) { printf("  Unknown station\n"); continue; }
        if (!bfs(s, d, parent)) { printf("  No route available\n"); continue; }
        printf("  Route: ");
        int hops = printPath(d, parent);
        printf("\n  Hops : %d\n", hops);
    }
    return 0;
}
