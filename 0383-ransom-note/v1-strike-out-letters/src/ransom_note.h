#ifndef RANSOM_NOTE_H
#define RANSOM_NOTE_H

#include <stdbool.h>

/* Returns whether the letters of magazine are enough to write ransom_note. */
bool can_construct(const char *ransom_note, const char *magazine);

#endif
