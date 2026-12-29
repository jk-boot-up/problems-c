#include "cinema_seats.h"

#include <stdbool.h>
#include <stdlib.h>

#include "hash_map.h"

int max_number_of_families(int n, int (*reserved)[2], int count) {
    const int left = 0x3c, middle = 0xf0, right = 0x3c0; /* bits 2-5, 4-7 and 6-9 */
    HashMap rows = {0};
    for (int i = 0; i < count; i++) *map_at(&rows, reserved[i][0]) |= 1 << reserved[i][1];
    int families = 2 * (n - rows.size);
    for (MapEntry *e = NULL; (e = map_next(&rows, e));) {
        bool l = (e->value & left) == 0, r = (e->value & right) == 0;
        if (l && r) families += 2;
        else if (l || r || (e->value & middle) == 0) families++;
    }
    map_free(&rows);
    return families;
}
