#include "text_editor.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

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
