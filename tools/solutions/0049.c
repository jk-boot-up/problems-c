//// h
/* Groups the indices of the strings that are anagrams of each other. The caller frees the groups. */
Vec2 group_anagrams(char *const *strs, int n);
//// v1
Vec2 group_anagrams(char *const *strs, int n) {
    Vec2 groups = {0};
    StrMap group_of = {0}; /* sorted letters -> index of the group */
    for (int i = 0; i < n; i++) {
        char *key = copy_str(strs[i]);
        qsort(key, strlen(key), 1, cmp_char);
        if (!smap_has(&group_of, key)) {
            smap_put(&group_of, key, groups.len);
            vec2_push(&groups, (Vec){0});
        }
        vec_push(&groups.data[smap_get(&group_of, key, 0)], i);
        free(key);
    }
    smap_free(&group_of);
    return groups;
}
//// v2
Vec2 group_anagrams(char *const *strs, int n) {
    Vec2 groups = {0};
    StrMap group_of = {0}; /* letter counts, as text -> index of the group */
    for (int i = 0; i < n; i++) {
        int count[26] = {0};
        for (const char *c = strs[i]; *c; c++) count[*c - 'a']++;
        StrBuf key = {0};
        for (int c = 0; c < 26; c++) {
            sb_int(&key, count[c]);
            sb_char(&key, ',');
        }
        if (!smap_has(&group_of, key.data)) {
            smap_put(&group_of, key.data, groups.len);
            vec2_push(&groups, (Vec){0});
        }
        vec_push(&groups.data[smap_get(&group_of, key.data, 0)], i);
        free(key.data);
    }
    smap_free(&group_of);
    return groups;
}
//// sub
Collect words in a `Map<String, List<String>>`. => A hash map gives the group of each key; a group lists the indices of its words.
//// test
TEST(example1) {
    /* eat, tea, ate / tan, nat / bat */
    CHECK_VEC2("[[0,1,3],[2,4],[5]]", group_anagrams(STRS("eat", "tea", "tan", "ate", "nat", "bat")));
}

TEST(empty_string) {
    CHECK_VEC2("[[0]]", group_anagrams(STRS("")));
}

TEST(single) {
    CHECK_VEC2("[[0]]", group_anagrams(STRS("a")));
}
