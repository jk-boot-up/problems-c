#ifndef SPREADSHEET_H
#define SPREADSHEET_H

/* A sheet with the columns A to Z; cells have names like "B12" and hold 0 at first. Release it with spreadsheet_free. */
typedef struct Spreadsheet Spreadsheet;

Spreadsheet *spreadsheet_create(int rows);
void spreadsheet_set_cell(Spreadsheet *s, const char *cell, int value);
void spreadsheet_reset_cell(Spreadsheet *s, const char *cell);
/* Returns the value of a formula "=x+y", where x and y are cells or numbers. */
int spreadsheet_get_value(const Spreadsheet *s, const char *formula);
void spreadsheet_free(Spreadsheet *s);

#endif
