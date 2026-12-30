//// h
/* Returns the name of a column (from 1 on) in a spreadsheet: A to Z, AA, AB, ... The caller frees it. */
char *convert_to_title(int column);
//// v1
char *convert_to_title(int column) {
    long long index = column - 1LL, size = 26; /* index among the names of this length */
    int length = 1;
    for (; index >= size; length++) {
        index -= size;
        size *= 26;
    }
    char *title = xmalloc((size_t)length + 1);
    title[length] = '\0';
    for (int i = length - 1; i >= 0; i--) {
        title[i] = (char)('A' + index % 26);
        index /= 26;
    }
    return title;
}
//// v2
char *convert_to_title(int column) {
    StrBuf title = {0};
    for (; column > 0; column /= 26) {
        column--;
        sb_char(&title, (char)('A' + column % 26));
    }
    for (int l = 0, r = title.len - 1; l < r; l++, r--) { /* the last letter was written first */
        char t = title.data[l];
        title.data[l] = title.data[r];
        title.data[r] = t;
    }
    return sb_take(&title);
}
//// test
TEST(titles) {
    int columns[] = {1, 26, 27, 28, 52, 701, 702, 703, INT_MAX};
    const char *names[] = {"A", "Z", "AA", "AB", "AZ", "ZY", "ZZ", "AAA", "FXSHRXW"};
    for (int i = 0; i < 9; i++) CHECK_STR_FREE(names[i], convert_to_title(columns[i]));
}
