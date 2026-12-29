#include "exam_confusion.h"

#include "util.h"

int max_consecutive_answers(const char *answer_key, int k) {
    int trues = 0, falses = 0, best = 0;
    for (const char *from = answer_key, *c = from; *c; c++) {
        if (*c == 'T') trues++; else falses++;
        while (imin(trues, falses) > k) {
            if (*from++ == 'T') trues--; else falses--;
        }
        best = imax(best, trues + falses);
    }
    return best;
}
