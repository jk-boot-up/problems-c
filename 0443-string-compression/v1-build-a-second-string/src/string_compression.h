#ifndef STRING_COMPRESSION_H
#define STRING_COMPRESSION_H

/* Replaces each run in the n characters by the letter and, if longer than 1, its length. Returns the new length. */
int compress(char *chars, int n);

#endif
