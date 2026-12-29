#include "excel_column_number.h"

int title_to_number(const char *title) {
    int result = 0;
    for (; *title; title++) result = result * 26 + (*title - 'A' + 1);
    return result;
}
