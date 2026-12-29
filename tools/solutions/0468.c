//// h
/* Returns "IPv4", "IPv6" or "Neither". */
const char *valid_ip_address(const char *query_ip);
//// v1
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
//// v2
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
//// sub
**Patterns.** An IPv4 part is `25[0-5]`, `2[0-4]d`, `1dd`, => **Patterns.** C itself has no regular expressions, but POSIX systems offer them in `<regex.h>`. An IPv4 part is `25[0-5]`, `2[0-4][0-9]`, `1[0-9][0-9]`,
**O(1)** — compiled once. => **O(1)** — the compiled patterns have a fixed size.
Split with limit `-1`, so that empty parts at the end are kept. => `strcspn` gives the length of each part up to the next separator; nothing is copied, and empty parts are noticed too.
**O(n)** — the parts. => **O(1)** — the parts stay inside the string.
//// test
TEST(examples) {
    CHECK_STR("IPv4", valid_ip_address("172.16.254.1"));
    CHECK_STR("IPv6", valid_ip_address("2001:0db8:85a3:0:0:8A2E:0370:7334"));
    CHECK_STR("Neither", valid_ip_address("256.256.256.256"));
    CHECK_STR("Neither", valid_ip_address("192.168.01.1"));
    CHECK_STR("Neither", valid_ip_address("1.1.1.1."));
    CHECK_STR("Neither", valid_ip_address("2001:0db8:85a3::8A2E:037j:7334"));
    CHECK_STR("Neither", valid_ip_address("02001:0db8:85a3:0000:0000:8a2e:0370:7334"));
    CHECK_STR("IPv4", valid_ip_address("0.0.0.0"));
    CHECK_STR("Neither", valid_ip_address("1.1.1"));
    CHECK_STR("Neither", valid_ip_address(""));
}
