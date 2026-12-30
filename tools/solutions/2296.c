//// h
/* A text with a cursor. Release it with text_editor_free. */
typedef struct TextEditor TextEditor;

TextEditor *text_editor_create(void);
/* Inserts text in front of the cursor. */
void text_editor_add(TextEditor *e, const char *text);
/* Deletes up to k letters in front of the cursor and returns their number. */
int text_editor_delete(TextEditor *e, int k);
/* Move the cursor by up to k letters and write the last (at most 10) letters in front of it to out. */
void text_editor_left(TextEditor *e, int k, char out[11]);
void text_editor_right(TextEditor *e, int k, char out[11]);
void text_editor_free(TextEditor *e);
//// v1
struct TextEditor {
    StrBuf text;
    int cursor;
};

static void write_tail(const TextEditor *e, char out[11]) {
    int length = imin(10, e->cursor);
    memcpy(out, e->text.data + e->cursor - length, (size_t)length);
    out[length] = '\0';
}

TextEditor *text_editor_create(void) {
    TextEditor *e = xcalloc(1, sizeof *e);
    sb_str(&e->text, ""); /* so that data is never NULL */
    return e;
}

void text_editor_add(TextEditor *e, const char *text) {
    int length = (int)strlen(text), behind = e->text.len - e->cursor;
    sb_mem(&e->text, text, length); /* makes room */
    char *at = e->text.data + e->cursor;
    memmove(at + length, at, (size_t)behind);
    memcpy(at, text, (size_t)length);
    e->cursor += length;
}

int text_editor_delete(TextEditor *e, int k) {
    int deleted = imin(k, e->cursor);
    char *at = e->text.data + e->cursor;
    memmove(at - deleted, at, (size_t)(e->text.len - e->cursor));
    e->text.len -= deleted;
    e->cursor -= deleted;
    return deleted;
}

void text_editor_left(TextEditor *e, int k, char out[11]) {
    e->cursor = imax(0, e->cursor - k);
    write_tail(e, out);
}

void text_editor_right(TextEditor *e, int k, char out[11]) {
    e->cursor = imin(e->text.len, e->cursor + k);
    write_tail(e, out);
}

void text_editor_free(TextEditor *e) {
    free(e->text.data);
    free(e);
}
//// v2
struct TextEditor {
    StrBuf left, right; /* the text in front of the cursor, and the text behind it in reverse order */
};

static void move(StrBuf *from, StrBuf *to, int k) {
    for (; k > 0 && from->len > 0; k--) sb_char(to, from->data[--from->len]);
}

static void write_tail(const TextEditor *e, char out[11]) {
    int length = imin(10, e->left.len);
    for (int i = 0; i < length; i++) out[i] = e->left.data[e->left.len - length + i];
    out[length] = '\0';
}

TextEditor *text_editor_create(void) { return xcalloc(1, sizeof(TextEditor)); }

void text_editor_add(TextEditor *e, const char *text) { sb_str(&e->left, text); }

int text_editor_delete(TextEditor *e, int k) {
    int deleted = imin(k, e->left.len);
    e->left.len -= deleted;
    return deleted;
}

void text_editor_left(TextEditor *e, int k, char out[11]) {
    move(&e->left, &e->right, k);
    write_tail(e, out);
}

void text_editor_right(TextEditor *e, int k, char out[11]) {
    move(&e->right, &e->left, k);
    write_tail(e, out);
}

void text_editor_free(TextEditor *e) {
    free(e->left.data);
    free(e->right.data);
    free(e);
}
//// test
TEST(example) {
    TextEditor *e = text_editor_create();
    char out[11];
    text_editor_add(e, "leetcode");
    CHECK_INT(4, text_editor_delete(e, 4));
    text_editor_add(e, "practice");
    text_editor_right(e, 3, out);
    CHECK_STR("etpractice", out);
    text_editor_left(e, 8, out);
    CHECK_STR("leet", out);
    CHECK_INT(4, text_editor_delete(e, 10));
    text_editor_left(e, 2, out);
    CHECK_STR("", out);
    text_editor_right(e, 6, out);
    CHECK_STR("practi", out);
    text_editor_free(e);
}

TEST(insert_in_the_middle) {
    TextEditor *e = text_editor_create();
    char out[11];
    text_editor_left(e, 1, out);
    CHECK_STR("", out);
    text_editor_add(e, "abef");
    text_editor_left(e, 2, out);
    CHECK_STR("ab", out);
    text_editor_add(e, "cd");
    text_editor_right(e, 9, out);
    CHECK_STR("abcdef", out);
    text_editor_free(e);
}
//// sub
Keep the text in one builder => Keep the text in one buffer
