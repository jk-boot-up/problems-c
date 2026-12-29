#include "validate_ip_address.h"

#include <ctype.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

static bool is_v4_part(const char *part, size_t length) {
    int value = 0;
    if (length == 0 || length > 3 || (length > 1 && part[0] == '0')) return false;
    for (size_t i = 0; i < length; i++) {
        if (!isdigit((unsigned char)part[i])) return false;
        value = 10 * value + part[i] - '0';
    }
    return value <= 255;
}

static bool is_v6_part(const char *part, size_t length) {
    return length > 0 && length <= 4 && strspn(part, "0123456789abcdefABCDEF") >= length;
}

/* Returns whether cutting at each separator gives this number of valid parts. */
static bool has_parts(const char *text, const char *separator, int parts, bool (*valid)(const char *, size_t)) {
    for (; parts > 0; parts--) {
        size_t length = strcspn(text, separator);
        if (!valid(text, length)) return false;
        text += length;
        if (parts > 1 && *text++ != *separator) return false;
    }
    return !*text;
}

const char *valid_ip_address(const char *query_ip) {
    if (has_parts(query_ip, ".", 4, is_v4_part)) return "IPv4";
    if (has_parts(query_ip, ":", 8, is_v6_part)) return "IPv6";
    return "Neither";
}
