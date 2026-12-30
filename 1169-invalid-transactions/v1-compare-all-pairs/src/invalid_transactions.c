#include "invalid_transactions.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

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
