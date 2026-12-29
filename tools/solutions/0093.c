//// h
/* Returns all IP addresses that result from setting three points into the digits s. */
StrVec restore_ip_addresses(const char *s);
//// v1
/* Returns whether these digits are a number from 0 to 255 without a 0 in front. */
static bool valid(const char *part, int length) {
    if (length > 3 || (length > 1 && part[0] == '0')) return false;
    int value = 0;
    for (int i = 0; i < length; i++) value = 10 * value + part[i] - '0';
    return value <= 255;
}

StrVec restore_ip_addresses(const char *s) {
    StrVec out = {0};
    int n = (int)strlen(s);
    for (int a = 1; a <= 3; a++) {
        for (int b = a + 1; b <= a + 3; b++) {
            for (int c = b + 1; c <= b + 3 && c < n; c++) {
                if (!valid(s, a) || !valid(s + a, b - a) || !valid(s + b, c - b) || !valid(s + c, n - c)) continue;
                char text[16];
                snprintf(text, sizeof text, "%.*s.%.*s.%.*s.%s", a, s, b - a, s + a, c - b, s + b, s + c);
                strvec_push(&out, copy_str(text));
            }
        }
    }
    return out;
}
//// v2
/* text holds the parts chosen so far, each followed by a point. */
static void backtrack(const char *s, int parts, char *text, int size, StrVec *out) {
    if (parts == 4) {
        if (!*s) strvec_push(out, copy_mem(text, size - 1)); /* without the last point */
        return;
    }
    int value = 0;
    for (int length = 1; length <= 3 && s[length - 1]; length++) {
        value = 10 * value + s[length - 1] - '0';
        if ((length > 1 && s[0] == '0') || value > 255) break;
        memcpy(text + size, s, (size_t)length);
        text[size + length] = '.';
        backtrack(s + length, parts + 1, text, size + length + 1, out);
    }
}

StrVec restore_ip_addresses(const char *s) {
    StrVec out = {0};
    char text[16];
    backtrack(s, 0, text, 0, &out);
    return out;
}
//// test
TEST(examples) {
    CHECK_STRVEC("[255.255.11.135,255.255.111.35]", restore_ip_addresses("25525511135"));
    CHECK_STRVEC("[0.0.0.0]", restore_ip_addresses("0000"));
    CHECK_STRVEC("[1.0.10.23,1.0.102.3,10.1.0.23,10.10.2.3,101.0.2.3]", restore_ip_addresses("101023"));
    CHECK_STRVEC("[255.255.255.255]", restore_ip_addresses("255255255255"));
    CHECK_STRVEC("[]", restore_ip_addresses("111"));
}
