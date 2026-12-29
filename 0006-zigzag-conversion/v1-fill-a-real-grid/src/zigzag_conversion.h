#ifndef ZIGZAG_CONVERSION_H
#define ZIGZAG_CONVERSION_H

/* Writes s in a zigzag over num_rows rows and returns it read row by row. The caller frees it. */
char *convert(const char *s, int num_rows);

#endif
