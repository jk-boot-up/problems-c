//// h
/*
 * Stores in out[i] the three alphabetically first products that begin with the first i + 1 letters of search_word, or fewer
 * if there are not so many. out has a place for each letter of the word; the caller frees the lists.
 */
void suggested_products(char *const *products, int n, const char *search_word, StrVec *out);
//// v1
void suggested_products(char *const *products, int n, const char *search_word, StrVec *out) {
    char **sorted = xmalloc((size_t)n * sizeof *sorted);
    memcpy(sorted, products, (size_t)n * sizeof *sorted);
    qsort(sorted, (size_t)n, sizeof *sorted, cmp_str);
    for (int length = 1; search_word[length - 1]; length++) {
        StrVec picks = {0};
        for (int i = 0; i < n && picks.len < 3; i++) {
            if (strncmp(sorted[i], search_word, (size_t)length) == 0) strvec_push(&picks, copy_str(sorted[i]));
        }
        out[length - 1] = picks;
    }
    free(sorted);
}
//// v2
void suggested_products(char *const *products, int n, const char *search_word, StrVec *out) {
    char **sorted = xmalloc((size_t)n * sizeof *sorted);
    memcpy(sorted, products, (size_t)n * sizeof *sorted);
    qsort(sorted, (size_t)n, sizeof *sorted, cmp_str);
    for (size_t length = 1; search_word[length - 1]; length++) {
        int lo = 0, hi = n; /* find the first product that is not smaller than the prefix */
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (strncmp(sorted[mid], search_word, length) < 0) lo = mid + 1; else hi = mid;
        }
        StrVec picks = {0};
        for (int i = lo; i < imin(lo + 3, n) && strncmp(sorted[i], search_word, length) == 0; i++) {
            strvec_push(&picks, copy_str(sorted[i]));
        }
        out[length - 1] = picks;
    }
    free(sorted);
}
//// test
TEST(example) {
    StrVec out[5];
    suggested_products(STRS("mobile", "mouse", "moneypot", "monitor", "mousepad"), "mouse", out);
    for (int i = 0; i < 2; i++) CHECK_STRVEC("[mobile,moneypot,monitor]", out[i]);
    for (int i = 2; i < 5; i++) CHECK_STRVEC("[mouse,mousepad]", out[i]);
}

TEST(one_product) {
    StrVec out[6];
    suggested_products(STRS("havana"), "havana", out);
    for (int i = 0; i < 6; i++) CHECK_STRVEC("[havana]", out[i]);
}

TEST(no_matches) {
    StrVec out[2];
    suggested_products(STRS("abc"), "xy", out);
    for (int i = 0; i < 2; i++) CHECK_STRVEC("[]", out[i]);
}
