/* P11 - Parking-Permit Table  (Topic: Hashing, Data structure: Hash table with linear probing and tombstones)
 * Commands: ADD permit | FIND permit | REMOVE permit | SHOW      hash(k) = k mod size */
#include <stdio.h>
#include <string.h>

#define MAXS 50
enum { EMPTY, USED, DELETED };

static int key[MAXS], state[MAXS], size;

int main(void) {
    char cmd[16];
    int x;
    if (scanf("%d", &size) != 1 || size < 1 || size > MAXS) { printf("Invalid table size\n"); return 1; }
    printf("Hash table created: size %d, hash(k) = k mod %d\n", size, size);
    while (scanf("%15s", cmd) == 1) {
        if (!strcmp(cmd, "ADD")) {
            if (scanf("%d", &x) != 1) break;
            int h = x % size, firstTomb = -1, tombProbe = 0, place = -1, probes = 0, dup = 0;
            for (int i = 0; i < size; i++) {
                int s = (h + i) % size;
                if (state[s] == EMPTY) { place = s; probes = i + 1; break; }
                if (state[s] == DELETED) { if (firstTomb == -1) { firstTomb = s; tombProbe = i + 1; } }
                else if (key[s] == x) { dup = 1; break; }
            }
            if (dup) { printf("ADD %d: permit already exists\n", x); continue; }
            if (firstTomb != -1) { place = firstTomb; probes = tombProbe; }     /* reuse a tombstone */
            if (place == -1) { printf("ADD %d: table is full\n", x); continue; }
            key[place] = x; state[place] = USED;
            printf("ADD %d: hash = %d, stored in slot %d after %d probe(s)%s\n", x, h, place, probes,
                   firstTomb != -1 ? " (reused a deleted slot)" : "");
        } else if (!strcmp(cmd, "FIND")) {
            if (scanf("%d", &x) != 1) break;
            int h = x % size, found = -1, probes = size;
            for (int i = 0; i < size; i++) {
                int s = (h + i) % size;
                if (state[s] == EMPTY) { probes = i + 1; break; }
                if (state[s] == USED && key[s] == x) { found = s; probes = i + 1; break; }
            }
            if (found >= 0) printf("FIND %d: found at slot %d after %d probe(s)\n", x, found, probes);
            else printf("FIND %d: not found after %d probe(s)\n", x, probes);
        } else if (!strcmp(cmd, "REMOVE")) {
            if (scanf("%d", &x) != 1) break;
            int h = x % size, found = -1;
            for (int i = 0; i < size; i++) {
                int s = (h + i) % size;
                if (state[s] == EMPTY) break;
                if (state[s] == USED && key[s] == x) { found = s; break; }
            }
            if (found >= 0) { state[found] = DELETED; printf("REMOVE %d: slot %d marked as deleted (tombstone)\n", x, found); }
            else printf("REMOVE %d: not found\n", x);
        } else if (!strcmp(cmd, "SHOW")) {
            printf("Table:\n");
            for (int i = 0; i < size; i++) {
                if (state[i] == USED) printf("  [%d] %d\n", i, key[i]);
                else if (state[i] == DELETED) printf("  [%d] <deleted>\n", i);
                else printf("  [%d] --\n", i);
            }
        } else printf("Unknown command %s\n", cmd);
    }
    return 0;
}
