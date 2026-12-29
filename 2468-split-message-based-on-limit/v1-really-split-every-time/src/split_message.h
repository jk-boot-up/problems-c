#ifndef SPLIT_MESSAGE_H
#define SPLIT_MESSAGE_H

#include "vec.h"

/*
 * Splits the message into the smallest number b of parts; part a gets the ending "<a/b>". Together with it, all parts have
 * the length limit, only the last one can be shorter. The result is empty if this is impossible. The caller frees it.
 */
StrVec split_message(const char *message, int limit);

#endif
