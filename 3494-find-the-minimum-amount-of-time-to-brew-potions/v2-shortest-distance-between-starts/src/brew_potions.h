#ifndef BREW_POTIONS_H
#define BREW_POTIONS_H

/*
 * n wizards work on m potions in the given orders. Wizard i needs skill[i] * mana[j] for potion j and must start as soon as
 * the wizard before has finished it. Returns the earliest time at which all potions are done.
 */
long long min_time(const int *skill, int n, const int *mana, int m);

#endif
