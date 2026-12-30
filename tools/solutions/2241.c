//// h
/* A cash machine with notes of 20, 50, 100, 200 and 500; it always prefers larger ones. Release it with atm_free. */
typedef struct Atm Atm;

Atm *atm_create(void);
/* Adds the numbers of notes, from 20 to 500. */
void atm_deposit(Atm *atm, const int banknotes_count[5]);
/* Pays the amount and writes the numbers of notes to notes. If this is not possible, returns false and pays nothing. */
bool atm_withdraw(Atm *atm, int amount, int notes[5]);
void atm_free(Atm *atm);
//// v1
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
        for (notes[i] = 0; amount >= VALUE[i] && atm->stock[i] > 0; notes[i]++) {
            amount -= VALUE[i];
            atm->stock[i]--;
        }
    }
    if (amount == 0) return true;
    for (int i = 0; i < 5; i++) atm->stock[i] += notes[i]; /* put everything back */
    return false;
}

void atm_free(Atm *atm) { free(atm); }
//// v2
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
//// test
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
