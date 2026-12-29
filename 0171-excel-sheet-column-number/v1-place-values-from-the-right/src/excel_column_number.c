#include "excel_column_number.h"

#include <string.h>

int title_to_number(const char *title) {
    long long number = 0, power = 1;
    for (int i = (int)strlen(title) - 1; i >= 0; i--) {
        number += (title[i] - 'A' + 1) * power;
        power *= 26;
    }
    return (int)number;
}
