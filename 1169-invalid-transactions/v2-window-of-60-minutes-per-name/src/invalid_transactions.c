#include "invalid_transactions.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "hash_map.h"
#include "util.h"
#include "vec.h"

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
