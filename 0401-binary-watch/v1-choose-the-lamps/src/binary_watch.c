#include "binary_watch.h"

#include <stdio.h>

#include "util.h"
#include "vec.h"

static const int LAMPS[] = {8, 4, 2, 1, 32, 16, 8, 4, 2, 1}; /* first the hours */

static void choose(int from, int left, int hour, int minute, StrVec *out) {
    if (hour > 11 || minute > 59) return;
    if (left == 0) {
        char time[24];
        snprintf(time, sizeof time, "%d:%02d", hour, minute);
        strvec_push(out, copy_str(time));
        return;
    }
    for (int i = from; i < 10; i++) {
        if (i < 4) choose(i + 1, left - 1, hour + LAMPS[i], minute, out);
        else choose(i + 1, left - 1, hour, minute + LAMPS[i], out);
    }
}

StrVec read_binary_watch(int turned_on) {
    StrVec out = {0};
    choose(0, turned_on, 0, 0, &out);
    return out;
}
