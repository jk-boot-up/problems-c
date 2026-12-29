//// h
/*
 * The answer key consists of T and F; at most k answers may be changed. Returns the longest possible run of equal answers.
 */
int max_consecutive_answers(const char *answer_key, int k);
//// v1
int max_consecutive_answers(const char *answer_key, int k) {
    int best = 0;
    for (const char *from = answer_key; *from; from++) {
        int trues = 0, falses = 0;
        for (const char *c = from; *c; c++) {
            if (*c == 'T') trues++; else falses++;
            if (imin(trues, falses) > k) break;
            best = imax(best, trues + falses);
        }
    }
    return best;
}
//// v2
int max_consecutive_answers(const char *answer_key, int k) {
    int trues = 0, falses = 0, best = 0;
    for (const char *from = answer_key, *c = from; *c; c++) {
        if (*c == 'T') trues++; else falses++;
        while (imin(trues, falses) > k) {
            if (*from++ == 'T') trues--; else falses--;
        }
        best = imax(best, trues + falses);
    }
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(4, max_consecutive_answers("TTFF", 2));
    CHECK_INT(3, max_consecutive_answers("TFFT", 1));
    CHECK_INT(5, max_consecutive_answers("TTFTTFTT", 1));
    CHECK_INT(1, max_consecutive_answers("F", 1));
}
