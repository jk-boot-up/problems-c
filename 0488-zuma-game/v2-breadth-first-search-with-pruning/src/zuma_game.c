#include "zuma_game.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "hash_map.h"
#include "util.h"

enum { SIZE = 32 };

typedef struct {
    char board[SIZE], hand[SIZE]; /* the hand is sorted */
    int steps;
} State;

typedef struct {
    State *data;
    int head, tail, capacity;
} Queue;

static void collapse(char *s) {
    for (int i = 0, j; s[i]; i = j) {
        for (j = i; s[j] == s[i];) j++;
        if (j - i < 3) continue;
        memmove(s + i, s + j, strlen(s + j) + 1);
        j = 0; /* start again */
    }
}

static void push(Queue *q, const State *s) {
    if (q->tail == q->capacity) {
        q->capacity = 2 * q->capacity + 16;
        q->data = xrealloc(q->data, (size_t)q->capacity * sizeof *q->data);
    }
    q->data[q->tail++] = *s;
}

int find_min_step(const char *board, const char *hand) {
    State start = {.steps = 0};
    strcpy(start.board, board);
    strcpy(start.hand, hand);
    qsort(start.hand, strlen(hand), 1, cmp_char);
    StrMap seen = {0};
    Queue queue = {0};
    int result = -1;
    push(&queue, &start);
    while (queue.head < queue.tail && result < 0) {
        State s = queue.data[queue.head++];
        for (int k = 0; s.hand[k]; k++) {
            char c = s.hand[k];
            if (k > 0 && s.hand[k - 1] == c) continue;
            State next = {.steps = s.steps + 1};
            snprintf(next.hand, SIZE, "%.*s%s", k, s.hand, s.hand + k + 1);
            for (int i = 0; s.board[i]; i++) {
                if (i > 0 && s.board[i - 1] == c) continue; /* the same as in front of this group */
                bool joins = s.board[i] == c, separates = i > 0 && s.board[i - 1] == s.board[i];
                if (!joins && !separates) continue;
                snprintf(next.board, SIZE, "%.*s%c%s", i, s.board, c, s.board + i);
                collapse(next.board);
                if (!*next.board && result < 0) result = next.steps;
                char key[2 * SIZE];
                snprintf(key, sizeof key, "%s %s", next.board, next.hand);
                if (*next.hand && smap_add(&seen, key)) push(&queue, &next);
            }
        }
    }
    smap_free(&seen);
    free(queue.data);
    return result;
}
