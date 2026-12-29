#include "gray_code.h"

#include "vec.h"

Vec gray_code(int n) {
    Vec codes = {0};
    vec_push(&codes, 0);
    for (int bit = 1; bit < 1 << n; bit *= 2) {
        for (int i = codes.len - 1; i >= 0; i--) vec_push(&codes, codes.data[i] | bit);
    }
    return codes;
}
