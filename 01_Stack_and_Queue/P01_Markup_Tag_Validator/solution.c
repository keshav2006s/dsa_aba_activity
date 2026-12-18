/* P01 - Mini-Markup Tag Validator  (Topic: Stack and Queue, Data structure: Stack)
 * Checks that every opening tag <x> has a matching closing tag </x> in the
 * correct nesting order. Self-closing tags such as <br/> need no closing tag. */
#include <stdio.h>
#include <string.h>

#define MAX_DEPTH 100
#define MAX_NAME  32

static char stk[MAX_DEPTH][MAX_NAME];   /* stack of open tag names */
static int top = -1;

static void validate(int lineNo, const char *s) {
    int n = (int)strlen(s), i = 0, maxDepth = 0;
    top = -1;
    while (i < n) {
        if (s[i] != '<') { i++; continue; }
        int pos = i + 1, j = i + 1;                 /* pos = 1-based position of '<' */
        while (j < n && s[j] != '>') j++;
        if (j >= n) {
            printf("Line %d: INVALID - tag at position %d is not terminated by '>'\n", lineNo, pos);
            return;
        }
        int a = i + 1, b = j - 1, closing = 0, selfClose = 0, k = 0;
        char name[MAX_NAME];
        if (a <= b && s[a] == '/') { closing = 1; a++; }
        else if (a <= b && s[b] == '/') { selfClose = 1; b--; }
        while (a <= b && k < MAX_NAME - 1) name[k++] = s[a++];
        name[k] = '\0';
        if (k == 0) {
            printf("Line %d: INVALID - empty tag name at position %d\n", lineNo, pos);
            return;
        }
        if (closing) {
            if (top == -1) {
                printf("Line %d: INVALID - closing tag </%s> at position %d has no opening tag\n", lineNo, name, pos);
                return;
            }
            if (strcmp(stk[top], name) != 0) {
                printf("Line %d: INVALID - expected </%s> but found </%s> at position %d\n", lineNo, stk[top], name, pos);
                return;
            }
            top--;                                   /* pop the matching tag */
        } else if (!selfClose) {
            if (top + 1 >= MAX_DEPTH) {
                printf("Line %d: INVALID - nesting deeper than %d levels\n", lineNo, MAX_DEPTH);
                return;
            }
            strcpy(stk[++top], name);                /* push the opening tag */
            if (top + 1 > maxDepth) maxDepth = top + 1;
        }
        i = j + 1;
    }
    if (top != -1) {
        printf("Line %d: INVALID - tag <%s> is never closed\n", lineNo, stk[top]);
        return;
    }
    printf("Line %d: VALID (maximum nesting depth %d)\n", lineNo, maxDepth);
}

int main(void) {
    char buf[1024];
    int t;
    if (!fgets(buf, sizeof buf, stdin) || sscanf(buf, "%d", &t) != 1) return 1;
    for (int line = 1; line <= t && fgets(buf, sizeof buf, stdin); line++) {
        buf[strcspn(buf, "\r\n")] = '\0';
        validate(line, buf);
    }
    return 0;
}
