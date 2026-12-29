#include "destination_city.h"

#include <string.h>

const char *dest_city(char *(*paths)[2], int n) {
    const char *city = paths[0][1];
    for (int i = 0; i < n; i++) {
        if (strcmp(paths[i][0], city) != 0) continue;
        city = paths[i][1];
        i = -1; /* search again from the beginning */
    }
    return city;
}
