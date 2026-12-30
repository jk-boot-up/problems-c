#include "spreadsheet.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

struct Spreadsheet {
    int (*cells)[26];
};

Spreadsheet *spreadsheet_create(int rows) {
    Spreadsheet *s = xmalloc(sizeof *s);
    s->cells = xcalloc((size_t)rows + 1, sizeof *s->cells);
    return s;
}

void spreadsheet_set_cell(Spreadsheet *s, const char *cell, int value) { s->cells[atoi(cell + 1)][cell[0] - 'A'] = value; }

void spreadsheet_reset_cell(Spreadsheet *s, const char *cell) { spreadsheet_set_cell(s, cell, 0); }

int spreadsheet_get_value(const Spreadsheet *s, const char *formula) {
    int sum = 0;
    for (const char *at = formula; at; at = strchr(at + 1, '+')) { /* at '=' or '+' */
        const char *operand = at + 1; /* atoi stops at the '+' */
        sum += isalpha((unsigned char)*operand) ? s->cells[atoi(operand + 1)][*operand - 'A'] : atoi(operand);
    }
    return sum;
}

void spreadsheet_free(Spreadsheet *s) {
    free(s->cells);
    free(s);
}
