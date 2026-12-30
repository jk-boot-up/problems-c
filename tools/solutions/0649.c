//// h
/*
 * Senators of the parties R and D act in turn, round after round, and each bans one of the other party. Returns the party
 * that remains, "Radiant" or "Dire".
 */
const char *predict_party_victory(const char *senate);
//// v1
const char *predict_party_victory(const char *senate) {
    int n = (int)strlen(senate), i = 0;
    bool *banned = xcalloc((size_t)n, sizeof *banned);
    while (true) {
        if (!banned[i]) {
            int j = (i + 1) % n;
            while (j != i && (banned[j] || senate[j] == senate[i])) j = (j + 1) % n;
            if (j == i) break; /* no opponent is left */
            banned[j] = true;
        }
        i = (i + 1) % n;
    }
    free(banned);
    return senate[i] == 'R' ? "Radiant" : "Dire";
}
//// v2
const char *predict_party_victory(const char *senate) {
    int n = (int)strlen(senate), r_head = 0, r_tail = 0, d_head = 0, d_tail = 0;
    int *r = xmalloc(2 * (size_t)n * sizeof *r), *d = xmalloc(2 * (size_t)n * sizeof *d); /* queues of turns */
    for (int i = 0; i < n; i++) {
        if (senate[i] == 'R') r[r_tail++] = i; else d[d_tail++] = i;
    }
    while (r_head < r_tail && d_head < d_tail) {
        int a = r[r_head++], b = d[d_head++];
        if (a < b) r[r_tail++] = a + n; else d[d_tail++] = b + n;
    }
    bool dire = r_head == r_tail;
    free(r);
    free(d);
    return dire ? "Dire" : "Radiant";
}
//// test
TEST(predicts) {
    CHECK_STR("Radiant", predict_party_victory("RD"));
    CHECK_STR("Dire", predict_party_victory("RDD"));
    CHECK_STR("Dire", predict_party_victory("DDRRR"));
    CHECK_STR("Radiant", predict_party_victory("RRDDD"));
}
