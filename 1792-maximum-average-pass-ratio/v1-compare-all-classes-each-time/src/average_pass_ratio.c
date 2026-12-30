#include "average_pass_ratio.h"

#include <stdlib.h>

#include "alloc.h"

typedef struct {
    double pass, total;
} Class;

/* Returns by how much one more student raises the ratio. */
static double gain(const Class *c) { return (c->pass + 1) / (c->total + 1) - c->pass / c->total; }

double max_average_ratio(int (*classes)[2], int n, int extra_students) {
    Class *now = xmalloc((size_t)n * sizeof *now);
    for (int i = 0; i < n; i++) now[i] = (Class){classes[i][0], classes[i][1]};
    while (extra_students-- > 0) {
        int best = 0;
        for (int i = 1; i < n; i++) {
            if (gain(&now[i]) > gain(&now[best])) best = i;
        }
        now[best].pass++;
        now[best].total++;
    }
    double sum = 0;
    for (int i = 0; i < n; i++) sum += now[i].pass / now[i].total;
    free(now);
    return sum / n;
}
