#include "unique_emails.h"

#include <stdlib.h>
#include <string.h>

#include "hash_map.h"
#include "vec.h"

int num_unique_emails(char *const *emails, int n) {
    StrMap seen = {0};
    for (int i = 0; i < n; i++) {
        StrBuf normal = {0};
        for (const char *c = emails[i]; *c != '+' && *c != '@'; c++) {
            if (*c != '.') sb_char(&normal, *c);
        }
        sb_str(&normal, strchr(emails[i], '@'));
        char *address = sb_take(&normal);
        smap_add(&seen, address);
        free(address);
    }
    int count = seen.map.size;
    smap_free(&seen);
    return count;
}
