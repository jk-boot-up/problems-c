#ifndef REMOVING_STARS_H
#define REMOVING_STARS_H

/* Every star removes itself and the closest letter on its left. Returns what remains; the caller frees it. */
char *remove_stars(const char *s);

#endif
