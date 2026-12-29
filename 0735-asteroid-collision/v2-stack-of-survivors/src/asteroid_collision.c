#include "asteroid_collision.h"

#include <stdbool.h>

#include "vec.h"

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
