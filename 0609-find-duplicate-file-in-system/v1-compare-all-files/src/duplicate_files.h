#ifndef DUPLICATE_FILES_H
#define DUPLICATE_FILES_H

#include "vec.h"

/*
 * Each of the n lines is a directory with its files, like "root/a 1.txt(content) 2.txt(content)". Returns one text for each
 * group of files with equal contents: their paths, separated by spaces. The groups may come in any order.
 */
StrVec find_duplicate(char *const *lines, int n);

#endif
