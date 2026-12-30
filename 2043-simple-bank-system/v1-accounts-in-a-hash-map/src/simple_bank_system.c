#include "simple_bank_system.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"

struct Bank {
    HashMap accounts; /* number -> balance */
};

Bank *bank_create(const long long *balance, int n) {
    Bank *bank = xcalloc(1, sizeof *bank);
    for (int i = 0; i < n; i++) map_put(&bank->accounts, i + 1, balance[i]);
    return bank;
}

bool bank_transfer(Bank *bank, int from, int to, long long money) {
    return map_has(&bank->accounts, to) && bank_withdraw(bank, from, money) && bank_deposit(bank, to, money);
}

bool bank_deposit(Bank *bank, int account, long long money) {
    long long *balance = map_find(&bank->accounts, account);
    if (!balance) return false;
    *balance += money;
    return true;
}

bool bank_withdraw(Bank *bank, int account, long long money) {
    long long *balance = map_find(&bank->accounts, account);
    if (!balance || *balance < money) return false;
    *balance -= money;
    return true;
}

void bank_free(Bank *bank) {
    map_free(&bank->accounts);
    free(bank);
}
