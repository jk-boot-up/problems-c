//// h
/*
 * Dominoes stand in a row; some are pushed to the left (L) or right (R) at the same time, the others stand (.). Returns the
 * final state. The caller frees it.
 */
char *push_dominoes(const char *dominoes);
//// v1
char *push_dominoes(const char *dominoes) {
    char *now = copy_str(dominoes), *next = copy_str(dominoes);
    for (bool changed = true; changed;) {
        changed = false;
        for (int i = 0; now[i]; i++) {
            if (now[i] != '.') continue;
            bool from_left = i > 0 && now[i - 1] == 'R', from_right = now[i + 1] == 'L';
            if (from_left == from_right) continue;
            next[i] = from_left ? 'R' : 'L';
            changed = true;
        }
        strcpy(now, next);
    }
    free(next);
    return now;
}
//// v2
char *push_dominoes(const char *dominoes) {
    char *d = copy_str(dominoes);
    int n = (int)strlen(d);
    for (int left = -1, i = 0; i <= n; i++) { /* left: the last pushed one before i */
        if (d[i] == '.') continue;
        char a = left < 0 ? 'L' : d[left], b = i == n ? 'R' : d[i];
        if (a == b) {
            memset(d + left + 1, a, (size_t)(i - left - 1));
        } else if (a == 'R') {
            for (int l = left + 1, r = i - 1; l < r; l++, r--) {
                d[l] = 'R';
                d[r] = 'L';
            }
        }
        left = i;
    }
    return d;
}
//// test
TEST(examples) {
    CHECK_STR_FREE("RR.L", push_dominoes("RR.L"));
    CHECK_STR_FREE("LL.RR.LLRRLL..", push_dominoes(".L.R...LR..L.."));
    CHECK_STR_FREE("...", push_dominoes("..."));
    CHECK_STR_FREE("RRR", push_dominoes("R.."));
}
