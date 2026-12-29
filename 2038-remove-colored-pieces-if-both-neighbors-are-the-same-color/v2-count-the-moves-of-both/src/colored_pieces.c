#include "colored_pieces.h"

#include <stdbool.h>

bool winner_of_game(const char *colors) {
    int difference = 0; /* moves of Alice minus moves of Bob */
    for (const char *c = colors; c[0] && c[1] && c[2]; c++) {
        if (c[0] == c[1] && c[1] == c[2]) difference += c[0] == 'A' ? 1 : -1;
    }
    return difference > 0;
}
