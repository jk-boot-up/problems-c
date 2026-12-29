#include "flip_image.h"

void flip_and_invert_image(int n, int image[n][n]) {
    for (int i = 0; i < n; i++) {
        int *row = image[i];
        for (int l = 0, r = n - 1; l <= r; l++, r--) {
            int left = row[l];
            row[l] = row[r] ^ 1;
            row[r] = left ^ 1;
        }
    }
}
