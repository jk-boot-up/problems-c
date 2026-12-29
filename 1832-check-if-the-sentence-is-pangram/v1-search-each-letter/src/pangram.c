#include "pangram.h"

#include <stdbool.h>
#include <string.h>

bool check_if_pangram(const char *sentence) {
    for (char c = 'a'; c <= 'z'; c++) {
        if (!strchr(sentence, c)) return false;
    }
    return true;
}
