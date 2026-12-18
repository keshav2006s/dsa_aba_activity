/* P05 - Roll-Number Range Lister  (Topic: Threaded Binary Trees, Data structure: Right-threaded BST)
 * A node with no right child keeps a thread (pointer) to its inorder successor,
 * so ranges can be listed without recursion or a stack. */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int key;
    struct Node *left, *right;
    int rthread;                 /* 1 => right is a thread to the inorder successor */
} Node;

static Node *insert(Node *root, int key, int *dup) {
    Node *par = NULL, *p = root;
    *dup = 0;
    while (p) {
        if (key == p->key) { *dup = 1; return root; }
        par = p;
        if (key < p->key) p = p->left;
        else p = p->rthread ? NULL : p->right;
    }
    Node *nn = malloc(sizeof(Node));
    nn->key = key; nn->left = NULL; nn->rthread = 1;
    if (!par) { nn->right = NULL; return nn; }          /* first node: successor is NULL */
    if (key < par->key) { nn->right = par; par->left = nn; }              /* thread to parent */
    else { nn->right = par->right; par->right = nn; par->rthread = 0; }   /* inherits parent's thread */
    return root;
}

static Node *leftmost(Node *p) { while (p && p->left) p = p->left; return p; }
static Node *successor(Node *p) { return p->rthread ? p->right : leftmost(p->right); }

int main(void) {
    int n, key, dup;
    Node *root = NULL;
    if (scanf("%d", &n) != 1 || n < 1) { printf("Invalid input\n"); return 1; }
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &key) != 1) { printf("Invalid input\n"); return 1; }
        root = insert(root, key, &dup);
        if (dup) printf("Duplicate roll number %d ignored\n", key);
    }

    printf("Inorder (via threads):");
    for (Node *p = leftmost(root); p; p = successor(p)) printf(" %d", p->key);
    printf("\n");

    int qn;
    if (scanf("%d", &qn) != 1) qn = 0;
    for (int qi = 1; qi <= qn; qi++) {
        int lo, hi, cnt = 0;
        if (scanf("%d %d", &lo, &hi) != 2) break;
        /* find the first key >= lo, then walk the threads until a key exceeds hi */
        Node *p = root, *start = NULL;
        while (p) {
            if (p->key >= lo) { start = p; p = p->left; }
            else p = p->rthread ? NULL : p->right;
        }
        printf("Query %d: range [%d, %d] ->", qi, lo, hi);
        for (Node *c = start; c && c->key <= hi; c = successor(c)) { printf(" %d", c->key); cnt++; }
        if (cnt) printf("  (%d roll numbers)\n", cnt);
        else printf(" none\n");
    }

    Node *p = leftmost(root);                      /* free every node using the threads */
    while (p) { Node *nx = successor(p); free(p); p = nx; }
    return 0;
}
