#include "atm.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

static const int VALUE[5] = {20, 50, 100, 200, 500};

struct Atm {
    long long stock[5];
};

Atm *atm_create(void) { return xcalloc(1, sizeof(Atm)); }

void atm_deposit(Atm *atm, const int banknotes_count[5]) {
    for (int i = 0; i < 5; i++) atm->stock[i] += banknotes_count[i];
}

bool atm_withdraw(Atm *atm, int amount, int notes[5]) {
    for (int i = 4; i >= 0; i--) {
        notes[i] = (int)lmin(atm->stock[i], amount / VALUE[i]);
        amount -= notes[i] * VALUE[i];
    }
    if (amount > 0) return false;
    for (int i = 0; i < 5; i++) atm->stock[i] -= notes[i];
    return true;
}

void atm_free(Atm *atm) { free(atm); }
