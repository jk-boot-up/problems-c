//// h
/* A sheet with the columns A to Z; cells have names like "B12" and hold 0 at first. Release it with spreadsheet_free. */
typedef struct Spreadsheet Spreadsheet;

Spreadsheet *spreadsheet_create(int rows);
void spreadsheet_set_cell(Spreadsheet *s, const char *cell, int value);
void spreadsheet_reset_cell(Spreadsheet *s, const char *cell);
/* Returns the value of a formula "=x+y", where x and y are cells or numbers. */
int spreadsheet_get_value(const Spreadsheet *s, const char *formula);
void spreadsheet_free(Spreadsheet *s);
//// v1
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
//// v2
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
//// test
TEST(examples) {
    Spreadsheet *s = spreadsheet_create(3);
    CHECK_INT(12, spreadsheet_get_value(s, "=5+7"));
    spreadsheet_set_cell(s, "A1", 10);
    CHECK_INT(16, spreadsheet_get_value(s, "=A1+6"));
    spreadsheet_set_cell(s, "B2", 15);
    CHECK_INT(25, spreadsheet_get_value(s, "=A1+B2"));
    spreadsheet_reset_cell(s, "A1");
    CHECK_INT(15, spreadsheet_get_value(s, "=A1+B2"));
    CHECK_INT(0, spreadsheet_get_value(s, "=C3+Z1"));
    spreadsheet_free(s);
}
