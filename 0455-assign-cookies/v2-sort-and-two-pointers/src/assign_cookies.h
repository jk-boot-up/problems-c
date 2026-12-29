#ifndef ASSIGN_COOKIES_H
#define ASSIGN_COOKIES_H

/* Child i needs a cookie of at least size g[i]; s holds the sizes. Returns how many children can get one. */
int find_content_children(const int *g, int children, const int *s, int cookies);

#endif
