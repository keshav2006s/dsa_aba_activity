/* P07 - Library Book-ID Manager  (Topic: Binary Search Trees, Data structure: BST)
 * Commands: INSERT id title | SEARCH id | DELETE id | MIN | MAX | HEIGHT | COUNT | INORDER */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node { int id; char title[32]; struct Node *l, *r; } Node;

static Node *root = NULL;

static Node *newNode(int id, const char *t) {
    Node *n = malloc(sizeof(Node));
    n->id = id; strncpy(n->title, t, 31); n->title[31] = '\0'; n->l = n->r = NULL;
    return n;
}
static Node *insert(Node *p, int id, const char *t, int *ok) {
    if (!p) { *ok = 1; return newNode(id, t); }
    if (id < p->id) p->l = insert(p->l, id, t, ok);
    else if (id > p->id) p->r = insert(p->r, id, t, ok);
    else *ok = 0;
    return p;
}
static Node *search(Node *p, int id) {
    while (p && p->id != id) p = id < p->id ? p->l : p->r;
    return p;
}
static Node *minNode(Node *p) { while (p && p->l) p = p->l; return p; }
static Node *maxNode(Node *p) { while (p && p->r) p = p->r; return p; }

static char note[80];
static Node *del(Node *p, int id) {
    if (!p) return NULL;
    if (id < p->id) p->l = del(p->l, id);
    else if (id > p->id) p->r = del(p->r, id);
    else {
        if (!p->l && !p->r) { strcpy(note, "leaf node"); free(p); return NULL; }
        if (!p->l || !p->r) {
            Node *c = p->l ? p->l : p->r;
            strcpy(note, "one child"); free(p); return c;
        }
        Node *s = minNode(p->r);                       /* inorder successor */
        sprintf(note, "two children, replaced by inorder successor %d", s->id);
        p->id = s->id; strcpy(p->title, s->title);
        int keep = s->id;
        char saved[80]; strcpy(saved, note);
        p->r = del(p->r, keep);
        strcpy(note, saved);
    }
    return p;
}
static int height(Node *p) { return p ? 1 + (height(p->l) > height(p->r) ? height(p->l) : height(p->r)) : 0; }
static int count(Node *p) { return p ? 1 + count(p->l) + count(p->r) : 0; }
static void inorder(Node *p) { if (p) { inorder(p->l); printf(" %d:%s", p->id, p->title); inorder(p->r); } }
static void freeTree(Node *p) { if (p) { freeTree(p->l); freeTree(p->r); free(p); } }

int main(void) {
    char cmd[16], title[64];
    int id;
    while (scanf("%15s", cmd) == 1) {
        if (!strcmp(cmd, "INSERT")) {
            int ok = 0;
            if (scanf("%d %63s", &id, title) != 2) break;
            root = insert(root, id, title, &ok);
            printf("INSERT %d: %s\n", id, ok ? "added" : "rejected (ID already exists)");
        } else if (!strcmp(cmd, "SEARCH")) {
            scanf("%d", &id);
            Node *p = search(root, id);
            if (p) printf("SEARCH %d: found \"%s\"\n", id, p->title);
            else   printf("SEARCH %d: not found\n", id);
        } else if (!strcmp(cmd, "DELETE")) {
            scanf("%d", &id);
            if (!search(root, id)) { printf("DELETE %d: not found\n", id); continue; }
            root = del(root, id);
            printf("DELETE %d: removed (%s)\n", id, note);
        } else if (!strcmp(cmd, "MIN")) {
            Node *p = minNode(root);
            if (p) printf("MIN: %d (%s)\n", p->id, p->title); else printf("MIN: library is empty\n");
        } else if (!strcmp(cmd, "MAX")) {
            Node *p = maxNode(root);
            if (p) printf("MAX: %d (%s)\n", p->id, p->title); else printf("MAX: library is empty\n");
        } else if (!strcmp(cmd, "HEIGHT")) printf("HEIGHT: %d level(s)\n", height(root));
        else if (!strcmp(cmd, "COUNT"))   printf("COUNT: %d book(s)\n", count(root));
        else if (!strcmp(cmd, "INORDER")) { printf("INORDER:"); inorder(root); printf("\n"); }
        else printf("Unknown command %s\n", cmd);
    }
    freeTree(root);
    return 0;
}
