#include "simple_bank_system.h"
#include "test.h"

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

int main(void) {
    RUN(example);
    return test_failures != 0;
}
