#ifndef INFECTION_SEQUENCES_H
#define INFECTION_SEQUENCES_H

/*
 * n people stand in a row; the m whose sorted positions are in sick are infected (m >= 1). Again and again a neighbour of an
 * infected person gets infected. Returns the number of possible orders, modulo 1,000,000,007.
 */
int number_of_sequence(int n, const int *sick, int m);

#endif
