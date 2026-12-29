#ifndef MAXIMUM_SPELL_DAMAGE_H
#define MAXIMUM_SPELL_DAMAGE_H

/*
 * Each spell can be cast once. After one with damage d, none with damage d - 2, d - 1, d + 1 or d + 2 can be cast. Returns
 * the largest total damage.
 */
long long maximum_total_damage(const int *power, int n);

#endif
