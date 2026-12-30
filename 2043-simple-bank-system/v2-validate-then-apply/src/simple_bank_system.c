#include "simple_bank_system.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

struct Bank {
    int n;
    long long balance[];
};

static bool exists(const Bank *bank, int account) { return account >= 1 && account <= bank->n; }

Bank *bank_create(const long long *balance, int n) {
    Bank *bank = xmalloc(sizeof *bank + (size_t)n * sizeof *balance);
    bank->n = n;
    memcpy(bank->balance, balance, (size_t)n * sizeof *balance);
    return bank;
}

bool bank_transfer(Bank *bank, int from, int to, long long money) {
    return exists(bank, to) && bank_withdraw(bank, from, money) && bank_deposit(bank, to, money);
}

bool bank_deposit(Bank *bank, int account, long long money) {
    if (!exists(bank, account)) return false;
    bank->balance[account - 1] += money;
    return true;
}

bool bank_withdraw(Bank *bank, int account, long long money) {
    if (!exists(bank, account) || bank->balance[account - 1] < money) return false;
    bank->balance[account - 1] -= money;
    return true;
}

void bank_free(Bank *bank) { free(bank); }
