#ifndef MIN_REMOVE_TO_MAKE_VALID_H
#define MIN_REMOVE_TO_MAKE_VALID_H

/* Removes as few brackets as possible so that the rest are matching pairs. The caller frees the result. */
char *min_remove_to_make_valid(const char *s);

#endif
