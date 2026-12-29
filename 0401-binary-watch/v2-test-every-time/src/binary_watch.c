#include "binary_watch.h"

#include <stdio.h>

#include "util.h"
#include "vec.h"

StrVec read_binary_watch(int turned_on) {
    StrVec out = {0};
    for (unsigned h = 0; h < 12; h++) {
        for (unsigned m = 0; m < 60; m++) {
            if (__builtin_popcount(h) + __builtin_popcount(m) != turned_on) continue;
            char time[24];
            snprintf(time, sizeof time, "%u:%02u", h, m);
            strvec_push(&out, copy_str(time));
        }
    }
    return out;
}
