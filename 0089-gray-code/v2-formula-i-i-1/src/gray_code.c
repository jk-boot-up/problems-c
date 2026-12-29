#include "gray_code.h"

#include "vec.h"

Vec gray_code(int n) {
    Vec out = {0};
    for (int i = 0; i < 1 << n; i++) vec_push(&out, i ^ (i >> 1));
    return out;
}
