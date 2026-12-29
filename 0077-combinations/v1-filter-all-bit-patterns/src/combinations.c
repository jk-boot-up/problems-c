#include "combinations.h"

#include "vec.h"

Vec2 combine(int n, int k) {
    Vec2 out = {0};
    for (int mask = (1 << n) - 1; mask >= 0; mask--) { /* the highest bit stands for 1, the lowest one for n */
        Vec chosen = {0};
        for (int x = 1; x <= n; x++) {
            if (mask >> (n - x) & 1) vec_push(&chosen, x);
        }
        if (chosen.len == k) vec2_push(&out, chosen);
        else vec_free(&chosen);
    }
    return out;
}
