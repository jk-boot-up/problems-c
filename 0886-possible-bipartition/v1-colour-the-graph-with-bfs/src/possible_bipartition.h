#ifndef POSSIBLE_BIPARTITION_H
#define POSSIBLE_BIPARTITION_H

#include <stdbool.h>

/* Each pair names two of the people 1 to n who dislike each other. Returns whether two groups without such pairs exist. */
bool possible_bipartition(int n, int (*dislikes)[2], int count);

#endif
