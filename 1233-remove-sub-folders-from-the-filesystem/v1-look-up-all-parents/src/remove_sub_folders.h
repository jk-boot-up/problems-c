#ifndef REMOVE_SUB_FOLDERS_H
#define REMOVE_SUB_FOLDERS_H

#include "vec.h"

/*
 * Each of the n different folders is a path like "/a/b", whose names consist of small letters. Returns the folders that do
 * not lie in another one, in any order.
 */
StrVec remove_subfolders(char *const *folders, int n);

#endif
