#ifndef H_INDEX_H
#define H_INDEX_H

/* Returns the largest h such that at least h papers have at least h citations each. */
int h_index(const int *citations, int n);

#endif
