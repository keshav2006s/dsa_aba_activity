/* P12 - Word-Frequency Analyser  (Topic: Hashing, Data structure: Hash table with separate chaining)
 * Input: K on the first line, then free text. Words are runs of letters, case-insensitive. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUCKETS 7
#define MAXW 32

typedef struct Node { char word[MAXW]; int count; struct Node *next; } Node;

static Node *table[BUCKETS];
static int total = 0, distinct = 0;

static unsigned hashWord(const char *w) {
    unsigned h = 0;
    for (; *w; w++) h = h * 31 + (unsigned char)*w;
    return h % BUCKETS;
}

static void addWord(const char *w) {
    unsigned b = hashWord(w);
    Node *p = table[b], *last = NULL;
    for (; p; last = p, p = p->next)
        if (!strcmp(p->word, w)) { p->count++; total++; return; }
    Node *nn = malloc(sizeof(Node));
    strcpy(nn->word, w); nn->count = 1; nn->next = NULL;
    if (last) last->next = nn; else table[b] = nn;        /* append at the end of the chain */
    distinct++; total++;
}

static int cmp(const void *a, const void *b) {
    const Node *x = *(Node *const *)a, *y = *(Node *const *)b;
    if (x->count != y->count) return y->count - x->count;
    return strcmp(x->word, y->word);
}

int main(void) {
    int K, c, len = 0;
    char w[MAXW];
    if (scanf("%d", &K) != 1 || K < 1) { printf("Invalid input\n"); return 1; }
    while ((c = getchar()) != EOF) {
        if (isalpha(c)) { if (len < MAXW - 1) w[len++] = (char)tolower(c); }
        else if (len) { w[len] = '\0'; addWord(w); len = 0; }
    }
    if (len) { w[len] = '\0'; addWord(w); }

    printf("Total words    : %d\n", total);
    printf("Distinct words : %d\n", distinct);
    printf("\nHash table (%d buckets, separate chaining)\n", BUCKETS);
    int longest = 0, longestB = 0;
    for (int b = 0; b < BUCKETS; b++) {
        int len2 = 0;
        printf("  Bucket %d:", b);
        for (Node *p = table[b]; p; p = p->next) { printf(" %s(%d)", p->word, p->count); len2++; }
        if (!len2) printf(" empty");
        printf("\n");
        if (len2 > longest) { longest = len2; longestB = b; }
    }
    printf("Longest chain  : bucket %d with %d word(s)\n", longestB, longest);

    Node **arr = malloc((distinct ? distinct : 1) * sizeof(Node *));
    int k = 0;
    for (int b = 0; b < BUCKETS; b++) for (Node *p = table[b]; p; p = p->next) arr[k++] = p;
    qsort(arr, distinct, sizeof(Node *), cmp);

    int show = K < distinct ? K : distinct;
    printf("\nTop %d word(s) by frequency\n", show);
    for (int i = 0; i < show; i++) printf("  %d. %-10s %d\n", i + 1, arr[i]->word, arr[i]->count);

    free(arr);
    for (int b = 0; b < BUCKETS; b++) { Node *p = table[b]; while (p) { Node *nx = p->next; free(p); p = nx; } }
    return 0;
}
