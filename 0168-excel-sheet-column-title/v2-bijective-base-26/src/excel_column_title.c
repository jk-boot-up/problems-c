#include "excel_column_title.h"

#include "vec.h"

char *convert_to_title(int column) {
    StrBuf title = {0};
    for (; column > 0; column /= 26) {
        column--;
        sb_char(&title, (char)('A' + column % 26));
    }
    for (int l = 0, r = title.len - 1; l < r; l++, r--) { /* the last letter was written first */
        char t = title.data[l];
        title.data[l] = title.data[r];
        title.data[r] = t;
    }
    return sb_take(&title);
}
