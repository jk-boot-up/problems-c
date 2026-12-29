#include "defang_ip_address.h"

#include <stdio.h>

#include "util.h"

char *defang_ip_addr(const char *address) {
    int a, b, c, d;
    char out[24]; /* longest result: 255[.]255[.]255[.]255 */
    sscanf(address, "%d.%d.%d.%d", &a, &b, &c, &d);
    snprintf(out, sizeof out, "%d[.]%d[.]%d[.]%d", a, b, c, d);
    return copy_str(out);
}
