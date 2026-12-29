#include "defang_ip_address.h"

#include "vec.h"

char *defang_ip_addr(const char *address) {
    StrBuf out = {0};
    for (; *address; address++) {
        if (*address == '.') sb_str(&out, "[.]");
        else sb_char(&out, *address);
    }
    return sb_take(&out);
}
