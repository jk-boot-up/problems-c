#include "sliding_puzzle.h"

#include <string.h>

#include "hash_map.h"

int sliding_puzzle(int board[2][3]) {
    static const int NEXT[6][4] = {{1, 3, -1}, {0, 2, 4, -1}, {1, 5, -1}, {0, 4, -1}, {1, 3, 5, -1}, {2, 4, -1}};
    char queue[720][7]; /* boards as texts of six digits */
    int moves[720] = {0}, head = 0, tail = 1, result = -1;
    for (int i = 0; i < 6; i++) queue[0][i] = (char)('0' + board[i / 3][i % 3]);
    queue[0][6] = '\0';
    StrMap seen = {0};
    smap_add(&seen, queue[0]);
    for (; head < tail && result < 0; head++) {
        if (strcmp(queue[head], "123450") == 0) result = moves[head];
        int zero = (int)strcspn(queue[head], "0");
        for (const int *to = NEXT[zero]; *to >= 0; to++) {
            char text[7];
            strcpy(text, queue[head]);
            text[zero] = text[*to];
            text[*to] = '0';
            if (!smap_add(&seen, text)) continue;
            strcpy(queue[tail], text);
            moves[tail++] = moves[head] + 1;
        }
    }
    smap_free(&seen);
    return result;
}
