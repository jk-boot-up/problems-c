#ifndef DUPLICATE_FOLDERS_H
#define DUPLICATE_FOLDERS_H

#include "vec.h"

/*
 * Each of the n paths is a list of folder names from the root; the path of every parent folder is also given. Folders that
 * contain the same subfolders (at least one, with the same content) are deleted, all at once. Returns the indices of the
 * paths that are left, in any order. The caller frees them.
 */
Vec delete_duplicate_folder(const StrVec *paths, int n);

#endif
