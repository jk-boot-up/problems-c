//// h
/*
 * customers[i] is 'Y' if customers come in hour i, otherwise 'N'. Each open hour without customers and each closed hour with
 * customers costs 1. Returns the earliest hour at which closing the shop costs least.
 */
int best_closing_time(const char *customers);
//// v1
int best_closing_time(const char *customers) {
    int n = (int)strlen(customers), best = n + 1, hour = 0;
    for (int j = 0; j <= n; j++) {
        int penalty = 0;
        for (int i = 0; i < n; i++) penalty += customers[i] == (i < j ? 'N' : 'Y');
        if (penalty >= best) continue;
        best = penalty;
        hour = j;
    }
    return hour;
}
//// v2
int best_closing_time(const char *customers) {
    int score = 0, best = 0, hour = 0;
    for (int i = 0; customers[i]; i++) {
        score += customers[i] == 'Y' ? 1 : -1;
        if (score <= best) continue;
        best = score;
        hour = i + 1;
    }
    return hour;
}
//// test
TEST(examples) {
    CHECK_INT(2, best_closing_time("YYNY"));
    CHECK_INT(0, best_closing_time("NNNNN"));
    CHECK_INT(4, best_closing_time("YYYY"));
    CHECK_INT(5, best_closing_time("NYNYYN"));
}
