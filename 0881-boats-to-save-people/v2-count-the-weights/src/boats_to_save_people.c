#include "boats_to_save_people.h"

#include <stdlib.h>

#include "alloc.h"

int num_rescue_boats(const int *people, int n, int limit) {
    int *count = xcalloc((size_t)limit + 1, sizeof *count);
    for (int i = 0; i < n; i++) count[people[i]]++;
    int boats = 0, left = n, light = 1, heavy = limit;
    while (left > 0) {
        while (count[heavy] == 0) heavy--;
        count[heavy]--;
        left--;
        boats++;
        while (left > 0 && count[light] == 0) light++;
        if (left > 0 && light + heavy <= limit) {
            count[light]--;
            left--;
        }
    }
    free(count);
    return boats;
}
