#ifndef RAND10_FROM_RAND7_H
#define RAND10_FROM_RAND7_H

/* Returns a random number from 1 to 10, each equally likely. rand7 does the same for 1 to 7 and is the only source used. */
int rand10(int (*rand7)(void));

#endif
