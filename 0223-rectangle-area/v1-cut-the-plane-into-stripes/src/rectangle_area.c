#include "rectangle_area.h"

#include <stdbool.h>

#include "util.h"

int compute_area(int ax1, int ay1, int ax2, int ay2, int bx1, int by1, int bx2, int by2) {
    int xs[] = {ax1, ax2, bx1, bx2}, ys[] = {ay1, ay2, by1, by2}, area = 0;
    sort_ints(xs, 4);
    sort_ints(ys, 4);
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            bool in_a = ax1 <= xs[i] && xs[i] < ax2 && ay1 <= ys[j] && ys[j] < ay2;
            bool in_b = bx1 <= xs[i] && xs[i] < bx2 && by1 <= ys[j] && ys[j] < by2;
            if (in_a || in_b) area += (xs[i + 1] - xs[i]) * (ys[j + 1] - ys[j]);
        }
    }
    return area;
}
