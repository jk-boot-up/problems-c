#ifndef SHORTEST_PATH_ALL_KEYS_H
#define SHORTEST_PATH_ALL_KEYS_H

/*
 * The grid has m rows: '@' is the start, '#' a wall, small letters are keys and capital letters their locks. Returns the
 * fewest steps to collect all keys (1 to 6), or -1.
 */
int shortest_path_all_keys(char *const *grid, int m);

#endif
