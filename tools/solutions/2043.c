//// h
/* A bank with accounts 1 to n. Release it with bank_free. */
typedef struct Bank Bank;

/* balance[i] is the money on account i + 1. */
Bank *bank_create(const long long *balance, int n);
/* Each function returns false and changes nothing if an account does not exist or holds too little money. */
bool bank_transfer(Bank *bank, int from, int to, long long money);
bool bank_deposit(Bank *bank, int account, long long money);
bool bank_withdraw(Bank *bank, int account, long long money);
void bank_free(Bank *bank);
//// v1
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
//// v2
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
//// sub
and `containsKey` replaces the range check. => and a failed lookup replaces the range check.
//// test
TEST(example) {
    Bank *bank = bank_create((long long[]){10, 100, 20, 50, 30}, 5);
    CHECK(bank_withdraw(bank, 3, 10));
    CHECK(bank_transfer(bank, 5, 1, 20));
    CHECK(bank_deposit(bank, 5, 20));
    CHECK(!bank_transfer(bank, 3, 4, 15));
    CHECK(!bank_withdraw(bank, 10, 50));
    CHECK(!bank_transfer(bank, 2, 9, 100));
    CHECK(bank_withdraw(bank, 2, 100));
    bank_free(bank);
}
