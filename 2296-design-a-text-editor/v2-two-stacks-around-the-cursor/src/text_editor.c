#include "text_editor.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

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
