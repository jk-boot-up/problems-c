#include "sort_colors.h"

void sort_colors(int *nums, int n) {
    int count[3] = {0};
    for (int i = 0; i < n; i++) count[nums[i]]++;
    int i = 0;
    for (int color = 0; color < 3; color++) {
        while (count[color]-- > 0) nums[i++] = color;
    }
}
