#include "good_substrings_of_three.h"

int count_good_substrings(const char *s) {
    int good = 0;
    for (; s[0] && s[1] && s[2]; s++) good += s[0] != s[1] && s[1] != s[2] && s[0] != s[2];
    return good;
}
