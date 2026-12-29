#include "text_editor.h"
#include "test.h"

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

int main(void) {
    RUN(example);
    RUN(insert_in_the_middle);
    return test_failures != 0;
}
