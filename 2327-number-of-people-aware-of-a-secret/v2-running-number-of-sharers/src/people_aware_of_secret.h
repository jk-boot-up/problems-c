#ifndef PEOPLE_AWARE_OF_SECRET_H
#define PEOPLE_AWARE_OF_SECRET_H

/*
 * One person learns a secret on day 1. Everybody tells one new person per day from delay days after learning it on, and
 * forgets it after forget days. Returns how many know it at the end of day n, modulo 1,000,000,007.
 */
int people_aware_of_secret(int n, int delay, int forget);

#endif
