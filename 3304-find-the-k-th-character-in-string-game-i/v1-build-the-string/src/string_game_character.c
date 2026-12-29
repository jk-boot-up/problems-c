#include "string_game_character.h"

#include <stdlib.h>

#include "vec.h"

char kth_character(int k) {
    StrBuf word = {0};
    sb_char(&word, 'a');
    while ((int)word.len < k) {
        for (int i = 0, n = (int)word.len; i < n; i++) {
            char c = word.data[i];
            sb_char(&word, c == 'z' ? 'a' : (char)(c + 1));
        }
    }
    char letter = word.data[k - 1];
    free(word.data);
    return letter;
}
