//// h
/*
 * In front of the '@' of an address, dots and everything from the first '+' on are ignored. Returns how many of the n
 * addresses are different.
 */
int num_unique_emails(char *const *emails, int n);
//// v1
/* Moves on to the next character in front of the '@' that counts, or to the '@'. */
static const char *skip(const char *s) {
    while (*s == '.') s++;
    return *s == '+' ? strchr(s, '@') : s;
}

static bool same(const char *a, const char *b) {
    while (true) {
        a = skip(a);
        b = skip(b);
        if (*a != *b) return false;
        if (*a == '@') return strcmp(a, b) == 0;
        a++;
        b++;
    }
}

int num_unique_emails(char *const *emails, int n) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        int j = 0;
        while (j < i && !same(emails[i], emails[j])) j++;
        count += j == i;
    }
    return count;
}
//// v2
int num_unique_emails(char *const *emails, int n) {
    StrMap seen = {0};
    for (int i = 0; i < n; i++) {
        StrBuf normal = {0};
        for (const char *c = emails[i]; *c != '+' && *c != '@'; c++) {
            if (*c != '.') sb_char(&normal, *c);
        }
        sb_str(&normal, strchr(emails[i], '@'));
        char *address = sb_take(&normal);
        smap_add(&seen, address);
        free(address);
    }
    int count = seen.map.size;
    smap_free(&seen);
    return count;
}
//// test
TEST(examples) {
    CHECK_INT(2, num_unique_emails(STRS("test.email+alex@leetcode.com", "test.e.mail+bob.cathy@leetcode.com",
                                        "testemail+david@lee.tcode.com")));
    CHECK_INT(3, num_unique_emails(STRS("a@leetcode.com", "b@leetcode.com", "c@leetcode.com")));
    CHECK_INT(1, num_unique_emails(STRS("a.b@x.com", "ab+@x.com", "a.b.+c.d@x.com")));
}
