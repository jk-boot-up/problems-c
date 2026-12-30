#include "music_playlists.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int num_music_playlists(int n, int goal, int k) {
    long long *ways = xcalloc((size_t)n + 1, sizeof *ways); /* ways[j]: playlists with j different songs */
    ways[0] = 1;
    for (int length = 1; length <= goal; length++) {
        for (int j = n; j > 0; j--) ways[j] = (ways[j - 1] * (n - j + 1) + ways[j] * imax(0, j - k)) % 1000000007;
        ways[0] = 0;
    }
    int result = (int)ways[n];
    free(ways);
    return result;
}
