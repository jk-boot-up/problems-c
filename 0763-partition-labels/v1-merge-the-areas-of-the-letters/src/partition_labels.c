#include "partition_labels.h"

#include <stdlib.h>
#include <string.h>

#include "util.h"
#include "vec.h"

Vec partition_labels(const char *s) {
    int areas[26][2], count = 0; /* first and last place of each letter that occurs */
    for (char c = 'a'; c <= 'z'; c++) {
        const char *first = strchr(s, c);
        if (!first) continue;
        areas[count][0] = (int)(first - s);
        areas[count++][1] = (int)(strrchr(s, c) - s);
    }
    qsort(areas, (size_t)count, sizeof *areas, cmp_first);
    Vec sizes = {0};
    int start = 0, end = areas[0][1];
    for (int i = 0; i < count; i++) {
        if (areas[i][0] > end) {
            vec_push(&sizes, end - start + 1);
            start = areas[i][0];
        }
        end = imax(end, areas[i][1]);
    }
    vec_push(&sizes, end - start + 1);
    return sizes;
}
