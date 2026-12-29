#include "atm.h"
#include "test.h"

TEST(examples) {
    int notes[5];
    Atm *atm = atm_create();
    atm_deposit(atm, (const int[]){0, 0, 1, 2, 1});
    CHECK(atm_withdraw(atm, 600, notes));
    CHECK_ARR(notes, 5, 0, 0, 1, 0, 1);
    atm_deposit(atm, (const int[]){0, 1, 0, 1, 1});
    CHECK(!atm_withdraw(atm, 600, notes));
    CHECK(atm_withdraw(atm, 550, notes));
    CHECK_ARR(notes, 5, 0, 1, 0, 0, 1);
    atm_free(atm);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
