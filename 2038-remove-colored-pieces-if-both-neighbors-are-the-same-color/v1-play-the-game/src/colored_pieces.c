#include "colored_pieces.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "util.h"

bool winner_of_game(const char *colors) {
    char *line = copy_str(colors), *at;
    bool alice = true;
    while ((at = strstr(line, alice ? "AAA" : "BBB"))) {
        memmove(at, at + 1, strlen(at)); /* one of three equal pieces; the '\0' moves, too */
        alice = !alice;
    }
    free(line);
    return !alice;
}
