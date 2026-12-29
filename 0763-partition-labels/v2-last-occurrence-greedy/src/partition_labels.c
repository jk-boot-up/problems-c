#include "partition_labels.h"

#include "util.h"
#include "vec.h"

Vec partition_labels(const char *s) {
    int last[26], start = 0, end = 0;
    for (int i = 0; s[i]; i++) last[s[i] - 'a'] = i;
    Vec sizes = {0};
    for (int i = 0; s[i]; i++) {
        end = imax(end, last[s[i] - 'a']);
        if (i == end) {
            vec_push(&sizes, end - start + 1);
            start = i + 1;
        }
    }
    return sizes;
}
