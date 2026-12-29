#ifndef RUSSIAN_DOLL_ENVELOPES_H
#define RUSSIAN_DOLL_ENVELOPES_H

/*
 * An envelope {width, height} fits into another one if both numbers are smaller. Returns how many can be put into each other
 * at most.
 */
int max_envelopes(int (*envelopes)[2], int n);

#endif
