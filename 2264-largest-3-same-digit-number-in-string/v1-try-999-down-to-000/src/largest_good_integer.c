#include "largest_good_integer.h"

#include <string.h>

const char *largest_good_integer(const char *num) {
    static const char *const GOOD[] = {"999", "888", "777", "666", "555", "444", "333", "222", "111", "000"};
    for (int i = 0; i < 10; i++) {
        if (strstr(num, GOOD[i])) return GOOD[i];
    }
    return "";
}
