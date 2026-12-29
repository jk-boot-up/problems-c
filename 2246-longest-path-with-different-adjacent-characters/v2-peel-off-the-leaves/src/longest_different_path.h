#ifndef LONGEST_DIFFERENT_PATH_H
#define LONGEST_DIFFERENT_PATH_H

/*
 * parent[i] is the parent of node i in a tree with the root 0, s[i] its letter. Returns the number of nodes on the longest
 * path on which neighbours have different letters.
 */
int longest_path(const int *parent, int n, const char *s);

#endif
