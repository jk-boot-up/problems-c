#include "validate_ip_address.h"

#include <regex.h>
#include <stdbool.h>
#include <stdlib.h>

#define V4 "(25[0-5]|2[0-4][0-9]|1[0-9][0-9]|[1-9]?[0-9])"
#define V6 "[0-9a-fA-F]{1,4}"

static bool matches(const char *text, const char *pattern) {
    regex_t compiled;
    if (regcomp(&compiled, pattern, REG_EXTENDED | REG_NOSUB) != 0) return false;
    bool found = regexec(&compiled, text, 0, NULL, 0) == 0;
    regfree(&compiled);
    return found;
}

const char *valid_ip_address(const char *query_ip) {
    if (matches(query_ip, "^" V4 "(\\." V4 "){3}$")) return "IPv4";
    if (matches(query_ip, "^" V6 "(:" V6 "){7}$")) return "IPv6";
    return "Neither";
}
