#include "spreadsheet.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "hash_map.h"
#include "util.h"

struct Spreadsheet {
    StrMap cells;
};

Spreadsheet *spreadsheet_create(int rows) {
    (void)rows;
    return xcalloc(1, sizeof(Spreadsheet));
}

void spreadsheet_set_cell(Spreadsheet *s, const char *cell, int value) { smap_put(&s->cells, cell, value); }

void spreadsheet_reset_cell(Spreadsheet *s, const char *cell) { smap_remove(&s->cells, cell); }

/* Returns the value of the operand with this many characters. */
static int value_of(const Spreadsheet *s, const char *operand, int length) {
    char *text = copy_mem(operand, length);
    int value = isalpha((unsigned char)*text) ? (int)smap_get(&s->cells, text, 0) : atoi(text);
    free(text);
    return value;
}

int spreadsheet_get_value(const Spreadsheet *s, const char *formula) {
    const char *first = formula + 1, *plus = strchr(first, '+');
    return value_of(s, first, (int)(plus - first)) + value_of(s, plus + 1, (int)strlen(plus + 1));
}

void spreadsheet_free(Spreadsheet *s) {
    smap_free(&s->cells);
    free(s);
}
