//// h
/*
 * Each transaction is "name,minute,amount,city"; names and cities have at most 10 letters. One is invalid if the amount is
 * over 1000, or if one with the same name in another city is at most 60 minutes away. Returns the invalid ones, in any order.
 */
StrVec invalid_transactions(char *const *transactions, int n);
//// v1
typedef struct {
    char name[11], city[11];
    int minute, amount;
} Transaction;

StrVec invalid_transactions(char *const *transactions, int n) {
    Transaction *all = xmalloc((size_t)n * sizeof *all);
    StrVec invalid = {0};
    for (int i = 0; i < n; i++) {
        sscanf(transactions[i], "%10[^,],%d,%d,%10s", all[i].name, &all[i].minute, &all[i].amount, all[i].city);
    }
    for (int i = 0; i < n; i++) {
        const Transaction *a = &all[i];
        bool bad = a->amount > 1000;
        for (int j = 0; j < n && !bad; j++) {
            const Transaction *b = &all[j];
            bad = strcmp(a->name, b->name) == 0 && strcmp(a->city, b->city) != 0 && abs(a->minute - b->minute) <= 60;
        }
        if (bad) strvec_push(&invalid, copy_str(transactions[i]));
    }
    free(all);
    return invalid;
}
//// v2
typedef struct {
    const char *line;
    char name[11], city[11];
    int minute, amount;
} Transaction;

static int by_name_and_time(const void *a, const void *b) {
    const Transaction *x = a, *y = b;
    int names = strcmp(x->name, y->name);
    return names != 0 ? names : x->minute - y->minute;
}

/* Adds the invalid ones of the n transactions of one person, which are sorted by time. */
static void check_person(const Transaction *all, int n, StrVec *invalid) {
    StrMap cities = {0}; /* transactions per city in the window */
    for (int i = 0, from = 0, to = 0; i < n; i++) {
        while (to < n && all[to].minute <= all[i].minute + 60) ++*smap_at(&cities, all[to++].city);
        for (; all[from].minute < all[i].minute - 60; from++) {
            if (--*smap_at(&cities, all[from].city) == 0) smap_remove(&cities, all[from].city);
        }
        if (all[i].amount > 1000 || cities.map.size > 1) strvec_push(invalid, copy_str(all[i].line));
    }
    smap_free(&cities);
}

StrVec invalid_transactions(char *const *transactions, int n) {
    Transaction *all = xmalloc((size_t)n * sizeof *all);
    StrVec invalid = {0};
    for (int i = 0; i < n; i++) {
        all[i].line = transactions[i];
        sscanf(transactions[i], "%10[^,],%d,%d,%10s", all[i].name, &all[i].minute, &all[i].amount, all[i].city);
    }
    qsort(all, (size_t)n, sizeof *all, by_name_and_time);
    for (int from = 0, to; from < n; from = to) {
        for (to = from; to < n && strcmp(all[to].name, all[from].name) == 0;) to++;
        check_person(all + from, to - from, &invalid);
    }
    free(all);
    return invalid;
}
//// test
TEST(examples) {
    CHECK_STRVEC_ANY("[alice,20,800,mtv,alice,50,100,beijing]",
                     invalid_transactions(STRS("alice,20,800,mtv", "alice,50,100,beijing")));
    CHECK_STRVEC_ANY("[alice,50,1200,mtv]", invalid_transactions(STRS("alice,20,800,mtv", "alice,50,1200,mtv")));
    CHECK_STRVEC_ANY("[bob,50,1200,mtv]", invalid_transactions(STRS("alice,20,800,mtv", "bob,50,1200,mtv")));
    CHECK_STRVEC_ANY("[]", invalid_transactions(STRS("a,0,10,x", "a,61,10,y")));
    CHECK_STRVEC_ANY("[a,0,10,x,a,0,10,x,a,60,10,y]", invalid_transactions(STRS("a,0,10,x", "a,60,10,y", "a,0,10,x")));
}
