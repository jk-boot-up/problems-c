#ifndef TEXT_EDITOR_H
#define TEXT_EDITOR_H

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

#endif
