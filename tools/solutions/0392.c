//// h
/* Returns whether s can be made from t by deleting characters. */
bool is_subsequence(const char *s, const char *t);
//// v1
bool is_subsequence(const char *s, const char *t) {
    if (*s == '\0') return true;
    if (*t == '\0') return false;
    return is_subsequence(*s == *t ? s + 1 : s, t + 1);
}
//// v2
bool is_subsequence(const char *s, const char *t) {
    for (; *t && *s; t++) {
        if (*s == *t) {
            s++;
        }
    }
    return *s == '\0';
}
//// v3
/* First index in the sorted list whose value is at least x. */
static int lower_bound(const Vec *list, int x) {
    int lo = 0, hi = list->len;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (list->data[mid] < x) lo = mid + 1; else hi = mid;
    }
    return lo;
}

bool is_subsequence(const char *s, const char *t) {
    Vec positions[26] = {{0}};
    for (int j = 0; t[j]; j++) vec_push(&positions[t[j] - 'a'], j);
    int next = 0;
    bool found = true;
    for (; *s && found; s++) {
        const Vec *places = &positions[*s - 'a'];
        int k = lower_bound(places, next);
        found = k < places->len;
        if (found) next = places->data[k] + 1;
    }
    for (int c = 0; c < 26; c++) vec_free(&positions[c]);
    return found;
}
//// test
TEST(found) {
    CHECK(is_subsequence("abc", "ahbgdc"));
}

TEST(not_found) {
    CHECK(!is_subsequence("axc", "ahbgdc"));
}

TEST(empty_is_always_subsequence) {
    CHECK(is_subsequence("", "abc"));
}
