#ifndef SIMPLE_BANK_SYSTEM_H
#define SIMPLE_BANK_SYSTEM_H

#include <stdbool.h>

/* A bank with accounts 1 to n. Release it with bank_free. */
typedef struct Bank Bank;

/* balance[i] is the money on account i + 1. */
Bank *bank_create(const long long *balance, int n);
/* Each function returns false and changes nothing if an account does not exist or holds too little money. */
bool bank_transfer(Bank *bank, int from, int to, long long money);
bool bank_deposit(Bank *bank, int account, long long money);
bool bank_withdraw(Bank *bank, int account, long long money);
void bank_free(Bank *bank);

#endif
