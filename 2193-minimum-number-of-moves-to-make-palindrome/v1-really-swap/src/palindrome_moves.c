#include "palindrome_moves.h"

#include <stdlib.h>
#include <string.h>

#include "util.h"

int min_moves_to_make_palindrome(const char *s) {
    char *text = copy_str(s);
    int from = 0, last = (int)strlen(s) - 1, moves = 0; /* the part that is left */
    for (; from < last; from++) {
        int partner = last;
        while (text[partner] != text[from]) partner--;
        if (partner == from) {
            moves += (last - from) / 2;
            continue;
        }
        moves += last - partner;
        memmove(text + partner, text + partner + 1, (size_t)(last - partner));
        last--;
    }
    free(text);
    return moves;
}
