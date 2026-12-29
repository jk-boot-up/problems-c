#include "assign_cookies.h"

#include <stdlib.h>

#include "util.h"

int find_content_children(const int *g, int children, const int *s, int cookies) {
    int *greed = copy_ints(g, children), *size = copy_ints(s, cookies), child = 0;
    sort_ints(greed, children);
    sort_ints(size, cookies);
    for (int j = 0; j < cookies && child < children; j++) {
        if (size[j] >= greed[child]) child++;
    }
    free(greed);
    free(size);
    return child;
}
