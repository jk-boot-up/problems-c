#include "jewels_and_stones.h"

#include <string.h>

int num_jewels_in_stones(const char *jewels, const char *stones) {
    int count = 0;
    for (; *stones; stones++) {
        if (strchr(jewels, *stones)) count++;
    }
    return count;
}
