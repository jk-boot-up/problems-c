#ifndef PUSH_DOMINOES_H
#define PUSH_DOMINOES_H

/*
 * Dominoes stand in a row; some are pushed to the left (L) or right (R) at the same time, the others stand (.). Returns the
 * final state. The caller frees it.
 */
char *push_dominoes(const char *dominoes);

#endif
