#include "to_lower_case.h"

#include "util.h"

char *to_lower_case(const char *s) {
    char *a = copy_str(s);
    for (char *c = a; *c; c++) {
        if (*c >= 'A' && *c <= 'Z') *c = (char)(*c + ('a' - 'A'));
    }
    return a;
}
