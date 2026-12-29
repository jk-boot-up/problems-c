#include "sort_people.h"

void sort_people(char *const *names, const int *heights, int n, const char **out) {
    for (int i = 0; i < n; i++) {
        int taller = 0;
        for (int j = 0; j < n; j++) taller += heights[j] > heights[i];
        out[taller] = names[i];
    }
}
