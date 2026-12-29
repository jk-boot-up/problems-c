#ifndef ALL_ONE_H
#define ALL_ONE_H

/* Counts strings. Release it with all_one_free. */
typedef struct AllOne AllOne;

AllOne *all_one_create(void);
/* Adds 1 to the count of the key, which is copied if it is new. */
void all_one_inc(AllOne *a, const char *key);
/* Subtracts 1 from the count of the key, which is known; at 0 it is removed. */
void all_one_dec(AllOne *a, const char *key);
/* Return a key with the largest and the smallest count, or "". The string is valid until the next change. */
const char *all_one_get_max_key(const AllOne *a);
const char *all_one_get_min_key(const AllOne *a);
void all_one_free(AllOne *a);

#endif
