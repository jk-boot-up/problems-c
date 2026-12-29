//// h
/*
 * Each asteroid has a size and flies right (positive) or left (negative). When two meet, the smaller one is destroyed, or
 * both if they are equal. Returns those that remain; the caller frees them.
 */
Vec asteroid_collision(const int *asteroids, int n);
//// v1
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
//// v2
Vec asteroid_collision(const int *asteroids, int n) {
    Vec stack = {0};
    for (int i = 0; i < n; i++) {
        int a = asteroids[i];
        bool alive = true;
        while (alive && a < 0 && stack.len > 0 && vec_top(&stack) > 0) {
            int top = vec_top(&stack);
            alive = top < -a;
            if (top <= -a) vec_pop(&stack);
        }
        if (alive) vec_push(&stack, a);
    }
    return stack;
}
//// test
TEST(examples) {
    CHECK_VEC("[5,10]", asteroid_collision(INTS(5, 10, -5)));
    CHECK_VEC("[]", asteroid_collision(INTS(8, -8)));
    CHECK_VEC("[10]", asteroid_collision(INTS(10, 2, -5)));
    CHECK_VEC("[-2,-1,1,2]", asteroid_collision(INTS(-2, -1, 1, 2)));
}
