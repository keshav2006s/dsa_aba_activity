/* P06 - Library Shelf (next / previous book)  (Topic: Threaded Binary Trees, Data structure: Double-threaded BST)
 * Left threads point to the inorder predecessor, right threads to the inorder successor. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    int key;
    struct Node *left, *right;
    int lthread, rthread;        /* 1 => the pointer is a thread, not a real child */
} Node;

static Node *root = NULL;

static Node *leftmost(Node *p)  { while (p && !p->lthread) p = p->left;  return p; }
static Node *rightmost(Node *p) { while (p && !p->rthread) p = p->right; return p; }
static Node *succ(Node *p) { return p->rthread ? p->right : leftmost(p->right); }
static Node *pred(Node *p) { return p->lthread ? p->left  : rightmost(p->left); }

static Node *search(int key) {
    Node *p = root;
    while (p) {
        if (key == p->key) return p;
        if (key < p->key) p = p->lthread ? NULL : p->left;
        else              p = p->rthread ? NULL : p->right;
    }
    return NULL;
}

static int insert(int key) {                      /* returns 0 if already present */
    Node *par = NULL, *p = root;
    while (p) {
        if (key == p->key) return 0;
        par = p;
        if (key < p->key) p = p->lthread ? NULL : p->left;
        else              p = p->rthread ? NULL : p->right;
    }
    Node *nn = malloc(sizeof(Node));
    nn->key = key; nn->lthread = nn->rthread = 1;
    if (!par) { nn->left = nn->right = NULL; root = nn; return 1; }
    if (key < par->key) {
        nn->left = par->left; nn->right = par;
        par->left = nn; par->lthread = 0;
    } else {
        nn->right = par->right; nn->left = par;
        par->right = nn; par->rthread = 0;
    }
    return 1;
}

int main(void) {
    int q;
    char cmd[16];
    if (scanf("%d", &q) != 1) return 1;
    while (q-- > 0 && scanf("%15s", cmd) == 1) {
        int x;
        if (!strcmp(cmd, "INSERT")) {
            scanf("%d", &x);
            printf("INSERT %d: %s\n", x, insert(x) ? "book added to the shelf" : "already on the shelf");
        } else if (!strcmp(cmd, "NEXT") || !strcmp(cmd, "PREV")) {
            scanf("%d", &x);
            Node *p = search(x);
            if (!p) { printf("%s %d: book %d is not on the shelf\n", cmd, x, x); continue; }
            Node *r = cmd[0] == 'N' ? succ(p) : pred(p);
            if (r) printf("%s %d: %d\n", cmd, x, r->key);
            else printf("%s %d: none (%d is the %s book)\n", cmd, x, x, cmd[0] == 'N' ? "last" : "first");
        } else if (!strcmp(cmd, "LIST")) {
            if (!root) { printf("Shelf is empty\n"); continue; }
            printf("Shelf (left to right):");
            for (Node *p = leftmost(root); p; p = succ(p)) printf(" %d", p->key);
            printf("\n");
        } else if (!strcmp(cmd, "REVERSE")) {
            if (!root) { printf("Shelf is empty\n"); continue; }
            printf("Shelf (right to left):");
            for (Node *p = rightmost(root); p; p = pred(p)) printf(" %d", p->key);
            printf("\n");
        } else printf("Unknown command %s\n", cmd);
    }
    Node *p = leftmost(root);
    while (p) { Node *nx = succ(p); free(p); p = nx; }
    return 0;
}
