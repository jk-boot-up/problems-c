#include "asteroid_collision.h"

#include <stdlib.h>
#include <string.h>

#include "vec.h"

static int next_collision(const Vec *row) {
    for (int i = 0; i + 1 < row->len; i++) {
        if (row->data[i] > 0 && row->data[i + 1] < 0) return i;
    }
    return -1;
}

static void remove_at(Vec *row, int i) {
    row->len--;
    memmove(row->data + i, row->data + i + 1, (size_t)(row->len - i) * sizeof *row->data);
}

Vec asteroid_collision(const int *asteroids, int n) {
    Vec row = vec_copy(asteroids, n);
    for (int i = next_collision(&row); i >= 0; i = next_collision(&row)) {
        int sum = row.data[i] + row.data[i + 1]; /* the sign shows the winner */
        if (sum >= 0) remove_at(&row, i + 1);
        if (sum <= 0) remove_at(&row, i);
    }
    return row;
}
