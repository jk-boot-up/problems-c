#ifndef ATM_H
#define ATM_H

#include <stdbool.h>

/* A cash machine with notes of 20, 50, 100, 200 and 500; it always prefers larger ones. Release it with atm_free. */
typedef struct Atm Atm;

Atm *atm_create(void);
/* Adds the numbers of notes, from 20 to 500. */
void atm_deposit(Atm *atm, const int banknotes_count[5]);
/* Pays the amount and writes the numbers of notes to notes. If this is not possible, returns false and pays nothing. */
bool atm_withdraw(Atm *atm, int amount, int notes[5]);
void atm_free(Atm *atm);

#endif
