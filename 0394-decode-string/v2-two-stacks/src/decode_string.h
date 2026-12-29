#ifndef DECODE_STRING_H
#define DECODE_STRING_H

/* Replaces every k[text] by k copies of the text, from the inside out. The caller frees the result. */
char *decode_string(const char *s);

#endif
