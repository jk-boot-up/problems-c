#ifndef CLEAR_STARS_H
#define CLEAR_STARS_H

/*
 * Each '*' disappears together with one copy of the smallest letter to its left. Returns the alphabetically first string
 * that can be left. The caller frees it.
 */
char *clear_stars(const char *s);

#endif
