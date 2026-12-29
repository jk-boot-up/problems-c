#ifndef SHUFFLE_ARRAY_H
#define SHUFFLE_ARRAY_H

/* Shuffles a copy of an array. Release it with shuffler_free. */
typedef struct Shuffler Shuffler;

Shuffler *shuffler_create(const int *nums, int n);
/* Writes the numbers in their original order to out. */
void shuffler_reset(const Shuffler *s, int *out);
/* Writes the numbers in a random order to out; all orders are equally likely. Seed it with srand. */
void shuffler_shuffle(const Shuffler *s, int *out);
void shuffler_free(Shuffler *s);

#endif
