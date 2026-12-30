//// h
/* Returns copies of all words (small letters, all different) that are a substring of another word. The caller frees them. */
StrVec string_matching(char *const *words, int n);
//// v1
StrVec string_matching(char *const *words, int n) {
    StrVec out = {0};
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == j || !strstr(words[j], words[i])) continue;
            strvec_push(&out, copy_str(words[i]));
            break;
        }
    }
    return out;
}
//// v2
typedef struct {
    int next[26]; /* indices of the children, 0 if there is none */
    int visits;
} Node;

StrVec string_matching(char *const *words, int n) {
    size_t most = 1; /* the root and at most one node per letter of each suffix */
    for (int i = 0; i < n; i++) most += strlen(words[i]) * (strlen(words[i]) + 1) / 2;
    Node *nodes = xcalloc(most, sizeof *nodes);
    int size = 1;
    for (int i = 0; i < n; i++) {
        for (const char *suffix = words[i]; *suffix; suffix++) {
            int node = 0;
            for (const char *c = suffix; *c; c++) {
                int *next = &nodes[node].next[*c - 'a'];
                if (*next == 0) *next = size++;
                node = *next;
                nodes[node].visits++;
            }
        }
    }
    StrVec out = {0};
    for (int i = 0; i < n; i++) {
        int node = 0;
        for (const char *c = words[i]; *c; c++) node = nodes[node].next[*c - 'a'];
        if (nodes[node].visits > 1) strvec_push(&out, copy_str(words[i]));
    }
    free(nodes);
    return out;
}
//// test
TEST(examples) {
    CHECK_STRVEC("[as,hero]", string_matching(STRS("mass", "as", "hero", "superhero")));
    CHECK_STRVEC("[et,code]", string_matching(STRS("leetcode", "et", "code")));
    CHECK_STRVEC("[]", string_matching(STRS("blue", "green", "bu")));
}
