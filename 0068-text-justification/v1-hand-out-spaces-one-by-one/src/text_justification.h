#ifndef TEXT_JUSTIFICATION_H
#define TEXT_JUSTIFICATION_H

#include "vec.h"

/* Packs the words into fully justified lines of max_width characters. The caller frees the lines. */
StrVec full_justify(char *const *words, int n, int max_width);

#endif
