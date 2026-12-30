#include "ways_to_form_target.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

int num_ways(char *const *words, int count, const char *target) {
    int size = (int)strlen(target);
    long long *ways = xcalloc((size_t)size + 1, sizeof *ways); /* ways[j]: for the first j letters */
    ways[0] = 1;
    for (int column = 0; words[0][column]; column++) {
        int letters[26] = {0};
        for (int w = 0; w < count; w++) letters[words[w][column] - 'a']++;
        for (int j = imin(size, column + 1); j > 0; j--) {
            ways[j] = (ways[j] + ways[j - 1] * letters[target[j - 1] - 'a']) % 1000000007;
        }
    }
    int result = (int)ways[size];
    free(ways);
    return result;
}
