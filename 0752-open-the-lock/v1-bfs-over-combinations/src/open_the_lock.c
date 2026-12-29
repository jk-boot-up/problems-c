#include "open_the_lock.h"

#include <string.h>

#include "hash_map.h"
#include "util.h"
#include "vec.h"

int open_lock(char *const *deadends, int n, const char *target) {
    StrMap seen = {0}; /* a deadend counts as seen, so it is never entered */
    StrVec queue = {0};
    for (int i = 0; i < n; i++) smap_add(&seen, deadends[i]);
    if (smap_add(&seen, "0000")) strvec_push(&queue, copy_str("0000"));
    int result = -1;
    for (int head = 0, moves = 0; head < queue.len && result < 0; moves++) {
        for (int level_end = queue.len; head < level_end && result < 0; head++) {
            if (strcmp(queue.data[head], target) == 0) result = moves;
            char lock[5];
            strcpy(lock, queue.data[head]);
            for (int w = 0; w < 4; w++) {
                char original = lock[w];
                for (int step = 1; step <= 9; step += 8) { /* 9 steps forward are one step back */
                    lock[w] = (char)('0' + (original - '0' + step) % 10);
                    if (smap_add(&seen, lock)) strvec_push(&queue, copy_str(lock));
                }
                lock[w] = original;
            }
        }
    }
    smap_free(&seen);
    strvec_free(&queue);
    return result;
}
