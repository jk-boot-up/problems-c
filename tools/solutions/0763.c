//// h
/* Cuts s into as many parts as possible so that every letter is in one part only. Returns their lengths; the caller frees them. */
Vec partition_labels(const char *s);
//// v1
Vec partition_labels(const char *s) {
    int areas[26][2], count = 0; /* first and last place of each letter that occurs */
    for (char c = 'a'; c <= 'z'; c++) {
        const char *first = strchr(s, c);
        if (!first) continue;
        areas[count][0] = (int)(first - s);
        areas[count++][1] = (int)(strrchr(s, c) - s);
    }
    qsort(areas, (size_t)count, sizeof *areas, cmp_first);
    Vec sizes = {0};
    int start = 0, end = areas[0][1];
    for (int i = 0; i < count; i++) {
        if (areas[i][0] > end) {
            vec_push(&sizes, end - start + 1);
            start = areas[i][0];
        }
        end = imax(end, areas[i][1]);
    }
    vec_push(&sizes, end - start + 1);
    return sizes;
}
//// v2
Vec partition_labels(const char *s) {
    int last[26], start = 0, end = 0;
    for (int i = 0; s[i]; i++) last[s[i] - 'a'] = i;
    Vec sizes = {0};
    for (int i = 0; s[i]; i++) {
        end = imax(end, last[s[i] - 'a']);
        if (i == end) {
            vec_push(&sizes, end - start + 1);
            start = i + 1;
        }
    }
    return sizes;
}
//// test
TEST(examples) {
    CHECK_VEC("[9,7,8]", partition_labels("ababcbacadefegdehijhklij"));
    CHECK_VEC("[10]", partition_labels("eccbbbbdec"));
    CHECK_VEC("[1,1,1]", partition_labels("abc"));
}
