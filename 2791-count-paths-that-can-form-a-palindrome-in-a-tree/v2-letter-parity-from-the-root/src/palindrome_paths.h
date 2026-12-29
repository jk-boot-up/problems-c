#ifndef PALINDROME_PATHS_H
#define PALINDROME_PATHS_H

/*
 * parent[i] is the parent of node i in a tree with the root 0, s[i] the letter of the edge between them. Returns the number
 * of pairs of nodes for which the letters on the path between them can be put in the order of a palindrome.
 */
long long count_palindrome_paths(const int *parent, int n, const char *s);

#endif
