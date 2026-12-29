#ifndef SIMPLIFY_PATH_H
#define SIMPLIFY_PATH_H

/* Returns the shortest form of an absolute Unix path. The caller frees it. */
char *simplify_path(const char *path);

#endif
