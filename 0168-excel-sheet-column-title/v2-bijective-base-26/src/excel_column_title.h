#ifndef EXCEL_COLUMN_TITLE_H
#define EXCEL_COLUMN_TITLE_H

/* Returns the name of a column (from 1 on) in a spreadsheet: A to Z, AA, AB, ... The caller frees it. */
char *convert_to_title(int column);

#endif
